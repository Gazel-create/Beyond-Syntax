#include <stdio.h>
#include <stdint.h>
#include <unistd.h>
#include <stdlib.h>
#include <inttypes.h>

int main(void){
	
	long page_size = sysconf(_SC_PAGESIZE);
	if (page_size == -1) {
		perror("sysconf");
		return 1;
	}
	
	if (page_size <=0 || (page_size & (page_size -1)) != 0) {
		fprintf(stderr, "Unexpected non-power-of two page size: %ld\n" , page_size);
		return 1;
	}

	uintptr_t ps = (uintptr_t)page_size;
	uintptr_t mask = ps - 1;
	unsigned int k = 0; // number of offset bits (log2 of page_size)
	for (uintptr_t tmp = ps; tmp > 1; tmp >>=1){
		k++;
	}

	printf("OS page size: %" PRIuPTR " bytes (k = %u, mask = 0x%" PRIXPTR ")\n\n", ps, k, mask); // should give "OS page size: %lu bytes (k = %u, mask = 0x%lX)\n\n"

	uint32_t *ptr = malloc(sizeof(uint32_t)* 12);
	if (ptr == NULL) {
		perror("malloc");
		return 1;
		}

	for (size_t i = 0; i< 12; ++i) {
		uint32_t *current = ptr + i;
		uintptr_t addr = (uintptr_t)current;

		uintptr_t page = addr >> k;
		uintptr_t offset = addr & mask;

		printf("i=%2zu addr=0x%" PRIxPTR " page=0x%" PRIxPTR" offet=0x%" PRIxPTR " (%" PRIuPTR ")\n", i, addr, page, offset, offset);
		}

		free(ptr);
		return 0;

}
