#ifndef ARENA_H
#define ARENA_H

#include <stdbool.h>
#include <unistd.h>
#include <stdint.h>

#define ARENA_DEFAULT_SIZE getpagesize()

typedef struct Pool {
	struct Pool *prev;
	size_t offset;
	size_t capacity;
	uint8_t heap[];
} Pool;

typedef struct Arena {
	Pool *head;
} Arena;

Arena apollo_arena_init(size_t capacity);
void *apollo_arena_alloc(Arena *arena, size_t size);
void apollo_arena_free(Arena *arena);

void print_arenas(Arena *arena);

#endif

//#define ARENA_IMPL // Just for lsp code color
#ifdef ARENA_IMPL

#include <sys/mman.h>
#include <assert.h>
#include <stdio.h>

#define alignptr(offset, alignment) ((offset) + alignment - 1) & ~(alignment - 1)

void print_arenas(Arena *arena) {
	Pool *tmp = arena->head;

	printf("ARENAS:\n");
	while (tmp != NULL) {
		printf("  Arena %p - %p\n", tmp->heap, &tmp->heap[tmp->capacity]);
		tmp = tmp->prev;
	}
	printf("END\n");
}

static Pool *alloc_pool(size_t capacity) {
	Pool *pool;

	pool = (Pool *)mmap(NULL, capacity, PROT_READ | PROT_WRITE, MAP_ANONYMOUS | MAP_PRIVATE, - 1, 0);
	assert(pool != MAP_FAILED);
	pool->capacity = capacity - sizeof(Pool);
	pool->prev = NULL;
	return (pool);
}

Arena apollo_arena_init(size_t capacity) {
	Arena arena;

	arena.head = alloc_pool(capacity);
	printf("Init arena %p - %p\n", arena.head->heap, &arena.head->heap[capacity]);
	return (arena);
}

void *apollo_arena_alloc(Arena *arena, size_t size) {
	size_t asize = alignptr(size, 16);
	void *ptr;

	if (arena->head->offset + asize > arena->head->capacity) {
		Pool *pool = alloc_pool(ARENA_DEFAULT_SIZE);
		pool->prev = arena->head;
		arena->head = pool;
	}
	ptr = &arena->head->heap[arena->head->offset];
	arena->head->offset += asize;
	printf("Alloc arena %p - %p\n", ptr, (char *)ptr + asize);
	return (ptr);
}

void apollo_arena_free(Arena *arena) {
	Pool *pool = arena->head;

	while (pool != NULL) {
		Pool *free = pool;
		pool = pool->prev;
		printf("Arena Free %p\n", free);
		munmap(free, free->capacity + sizeof(Pool));
	}
}

#endif
