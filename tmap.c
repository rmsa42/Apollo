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

void test_rehash() {
	HMap hmap = HMap_init();
	size_t bucket_count = HMap_bucket_nbr(&hmap);
	int key = 1;

	//HMap_push(&hmap, 10, 30);
	int index = hash((void *)&key, sizeof(int), bucket_count);
	key = 15;
	int index2 = hash((void *)&key, sizeof(int), bucket_count);
	printf("Index %d %d\n", index, index2);

	key = 1;
	index = hash((void *)&key, sizeof(int), 26);
	key = 15;
	index2 = hash((void *)&key, sizeof(int), 26);
	printf("Index %d %d\n", index, index2);

	HMap_push(&hmap, 200, 30);
	HMap_push(&hmap, 43, 30);
	HMap_push(&hmap, 2, 30);
	HMap_push(&hmap, 2, 30);
	HMap_push(&hmap, 4, 30);
	HMap_push(&hmap, 6, 30);
	HMap_push(&hmap, 13, 30);
	//HMap_remove(&hmap, 4);

	HMap_push(&hmap, 15, 30);
	HMap_push(&hmap, 1, 30);

	printf("Load Factor %f\n", HMap_load_factor(&hmap));
	printf("Old hmap %p\n", hmap.bucket);
	HMap_print(&hmap);
	HMap_rehash(&hmap);
	printf("New hmap %p\n", hmap.bucket);
	HMap_print(&hmap);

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
	printf("Size %zu, BucketNbr %zu\n", HMap_size(&hmap), HMap_bucket_nbr(&hmap));

	//HMap_rehash(&hmap);

	HMap_free(&hmap);

	test_rehash();
	return (0);
}
