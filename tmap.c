#include "apollo_containers.h"
#include <x86intrin.h>
#include <stdlib.h>
#include <stdio.h>

HASHMAP_DECL(HMap, int, int);
HASHMAP_IMPL(HMap, int, int);

void test() {
	HMap hmap = HMap_init();
	size_t size = 1;
	unsigned long long time = __rdtsc();

	for (size_t i = 0; i < size; i++) {
		HMap_push(&hmap, i, i * 10);
	}

	for (size_t i = 0; i < size; i++) {
		HMap_get(&hmap, i);
	}
	unsigned long long t = __rdtsc() - time;
	printf("Time: %llu\n", t);

	HMap_free(&hmap);
}

int main() {
	HMap hmap = HMap_init();

	printf("Load Factor %f\n", HMap_load_factor(&hmap));
	printf("Hmap %p\n", hmap.bucket);
	HMap_push(&hmap, 10, 20);
	printf("Load Factor %f\n", HMap_load_factor(&hmap));
	printf("10 %p\n", hmap.bucket[4]);
	HMap_push(&hmap, 20, 30);
	printf("Get %d\n", HMap_get(&hmap, 10));
	printf("Get %d\n", HMap_get(&hmap, 20));
	HMap_remove(&hmap, 10);
	HMap_push(&hmap, 10, 20);
	printf("10 %p\n", hmap.bucket[4]);
	printf("Get %d\n", HMap_get(&hmap, 10));
	HMap_push(&hmap, 30, 40);
	printf("Get %d\n", HMap_get(&hmap, 30));
	printf("Load Factor %f\n", HMap_load_factor(&hmap));

	HMap_free(&hmap);
	return (0);
}
