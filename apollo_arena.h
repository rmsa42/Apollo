#ifndef ARENA_H
#define ARENA_H

#include <stdbool.h>
#include <unistd.h>

typedef struct Arena {
	void *heap;
	size_t offset;
	size_t capacity;
} Arena;

#endif

//#define ARENA_IMPL // Just for lsp code color
#ifdef ARENA_IMPL

#include <sys/mman.h>
#include <assert.h>
#include <stdio.h>

#define alignptr(offset, alignment) ((offset) + alignment - 1) & ~(alignment - 1)

static Arena apollo_arena_init(size_t capacity) {
	Arena arena;

	arena.capacity = capacity;
	arena.offset = 0;
	arena.heap = mmap(NULL, arena.capacity, PROT_READ | PROT_WRITE, MAP_ANONYMOUS | MAP_PRIVATE, -1, 0);
	assert(arena.heap != MAP_FAILED);
	printf("Init arena %p - %p\n", arena.heap, (char *)arena.heap + arena.capacity);
	return (arena);
}

static void *apollo_arena_alloc(Arena *arena, size_t size) {
	size_t asize = alignptr(size, 16);
	void *ptr = (char *)arena->heap + arena->offset;

	arena->offset += asize;
	if (arena->offset > arena->capacity) {
		printf("No more Memory\n");
		return (NULL);
	}
	printf("Alloc arena %p - %p\n", ptr, (char *)ptr + asize);
	return (ptr);
}

static void apollo_arena_free(Arena *arena) {
	munmap(arena->heap, arena->capacity);
	printf("Arena Free %p\n", arena->heap);
}

#endif
