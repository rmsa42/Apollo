#define ARENA_IMPL
#include "apollo_arena.h"

Arena arena;

int main() {
	arena = apollo_arena_init(getpagesize());

	char *ptr = apollo_arena_alloc(&arena, sizeof(char) * 10);

	for (int i = 0; i < 10; i++) {
		ptr[i] = i + 'a';
	}
	ptr[9] = '\0';
	printf("String %s\n", ptr);

	int *inbrs = apollo_arena_alloc(&arena, sizeof(int) * 5);

	printf("Inbrs\n");
	for (int i = 0; i < 5; i++) {
		inbrs[i] = i + 'a';
		printf(" %d\n", inbrs[i]);
	}

	char *lol = apollo_arena_alloc(&arena, 4000);

	lol = apollo_arena_alloc(&arena, 4000);
	lol = apollo_arena_alloc(&arena, 4000);
	lol = apollo_arena_alloc(&arena, 4000);

	print_arenas(&arena);
	apollo_arena_free(&arena);
}
