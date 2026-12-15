#pragma once

#include <stdbool.h>
#include <stdlib.h>

// General Macros
#define GET_ARG1(a, ...)		   a
#define GET_ARG2(a, b, ...)		   b
#define GET_ARG3(a, b, c, ...)	   c
#define EXPAND(macro, ...)		   macro(__VA_ARGS__)
#define _CAT(A, B)				   A##B
#define CAT(A, B)				   _CAT(A, B)
#define FUNC_DECL(name, func_name) CAT(name, func_name)
// End General Macros

// Dynamic Arrays
#define APOLLO_ARR_INIT_CAPACITY 1

typedef struct Apollo_arr_header {
	int count;
	int capacity;
} Apollo_arr_header;

#define GET_APOLLO_ARR_HEADER(arr) ((Apollo_arr_header *)(arr) - 1)

#define apollo_arr_init(arr, cap, type_size)                                             \
	{                                                                                    \
		Apollo_arr_header *header = malloc(sizeof(Apollo_arr_header) + cap * type_size); \
                                                                                         \
		header->count = 0;                                                               \
		header->capacity = cap;                                                          \
		(arr) = (void *)(header + 1);                                                    \
	}

#define apollo_arr_push(arr, v)                                                                      \
	{                                                                                                \
		if ((arr) == NULL) {                                                                         \
			apollo_arr_init(arr, APOLLO_ARR_INIT_CAPACITY, sizeof(*(arr)));                          \
		}                                                                                            \
		Apollo_arr_header *header = GET_APOLLO_ARR_HEADER(arr);                                      \
                                                                                                     \
		if (header->capacity <= header->count) {                                                     \
			header->capacity *= 2;                                                                   \
			header = realloc(header, sizeof(Apollo_arr_header) + header->capacity * sizeof(*(arr))); \
			(arr) = (void *)(header + 1);                                                            \
		}                                                                                            \
		(arr)[header->count++] = (v);                                                                \
	}

#define apollo_arr_pop(arr)                                     \
	{                                                           \
		Apollo_arr_header *header = GET_APOLLO_ARR_HEADER(arr); \
                                                                \
		header->count--;                                        \
	}

#define apollo_arr_at(arr, i) (arr)[i]

#define apollo_arr_front(arr) apollo_arr_at(arr, 0)

#define apollo_arr_back(arr) apollo_arr_at(arr, GET_APOLLO_ARR_HEADER(arr)->count - 1)

#define apollo_arr_size(arr) GET_APOLLO_ARR_HEADER(arr)->count

#define apollo_arr_capacity(arr) GET_APOLLO_ARR_HEADER(arr)->capacity

#define apollo_arr_empty(arr) arr == NULL ? true : false

#define apollo_arr_free(arr) free(GET_APOLLO_ARR_HEADER(arr))
// End Dynamic Arrays

// Stack (LIFO)
#define apollo_stack_push(stack, v) apollo_arr_push(stack, v)

#define apollo_stack_pop(stack) apollo_arr_pop(stack)

#define apollo_stack_top(stack) apollo_arr_back(stack)

#define apollo_stack_size(stack) apollo_arr_size(stack)

#define apollo_stack_empty(stack) apollo_arr_empty(stack)

#define apollo_stack_free(stack) apollo_arr_free(stack)
// End Stack (LIFO)

// List
#define LIST_DECL(LIST_NAME, LIST_TYPE)														 \
																							 \
	typedef struct LIST_NAME {                                                               \
		LIST_TYPE data;                                                                      \
		struct LIST_NAME *next;                                                              \
	} LIST_NAME;                                                                             \
																							 \
	void FUNC_DECL(LIST_NAME, _push_back)(LIST_NAME **list, LIST_TYPE v);					 \
	void FUNC_DECL(LIST_NAME, _push_front)(LIST_NAME **list, LIST_TYPE v);					 \
	void FUNC_DECL(LIST_NAME, _pop_front)(LIST_NAME **list);								 \
	void FUNC_DECL(LIST_NAME, _pop_back)(LIST_NAME **list);									 \
	size_t FUNC_DECL(LIST_NAME, _size)(LIST_NAME *list);									 \
	LIST_NAME *FUNC_DECL(LIST_NAME, _front)(LIST_NAME *list);                       		 \
	LIST_NAME *FUNC_DECL(LIST_NAME, _back)(LIST_NAME *list);                        		 \
	bool FUNC_DECL(LIST_NAME, _empty)(LIST_NAME *list);										 \
	void FUNC_DECL(LIST_NAME, _free)(LIST_NAME **list);										 \
	void FUNC_DECL(LIST_NAME, _free_cb)(LIST_NAME **list, void (*cb)(LIST_NAME *));			 \

#define LIST_IMPL(LIST_NAME, LIST_TYPE)                                                      \
                                                                                             \
	void FUNC_DECL(LIST_NAME, _push_back)(LIST_NAME **list, LIST_TYPE v) {					 \
		LIST_NAME *ptr = (LIST_NAME *)malloc(sizeof(LIST_NAME));                             \
                                                                                             \
		ptr->data = v;                                                                       \
		if (*list == NULL) {                                                                 \
			ptr->next = ptr;                                                                 \
		} else {                                                                             \
			ptr->next = (*list)->next;                                                       \
			(*list)->next = ptr;                                                             \
		}                                                                                    \
		*list = ptr;                                                                         \
	}                                                                                        \
                                                                                             \
	void FUNC_DECL(LIST_NAME, _push_front)(LIST_NAME **list, LIST_TYPE v) {					 \
		LIST_NAME *ptr = (LIST_NAME *)malloc(sizeof(LIST_NAME));                             \
                                                                                             \
		ptr->data = v;                                                                       \
		if (*list == NULL) {                                                                 \
			ptr->next = ptr;                                                                 \
			*list = ptr;                                                                     \
			return;                                                                          \
		}                                                                                    \
		ptr->next = (*list)->next;                                                           \
		(*list)->next = ptr;                                                                 \
	}                                                                                        \
                                                                                             \
	void FUNC_DECL(LIST_NAME, _pop_front)(LIST_NAME **list) {								 \
		if (*list == NULL) {                                                                 \
			return;                                                                          \
		}                                                                                    \
		LIST_NAME *tmp = (*list)->next;                                                      \
                                                                                             \
		(*list)->next = tmp->next;                                                           \
		if (*list == tmp) {                                                                  \
			*list = NULL;                                                                    \
		}                                                                                    \
		free(tmp);                                                                           \
	}                                                                                        \
                                                                                             \
	void FUNC_DECL(LIST_NAME, _pop_back)(LIST_NAME **list) {								 \
		if (*list == NULL) {                                                                 \
			return;                                                                          \
		}                                                                                    \
		LIST_NAME *tmp = *list;                                                              \
                                                                                             \
		while (tmp->next != *list) {                                                         \
			tmp = tmp->next;                                                                 \
		}                                                                                    \
		tmp->next = (*list)->next;                                                           \
		if (*list == tmp) {                                                                  \
			tmp = NULL;                                                                      \
		}                                                                                    \
		free(*list);                                                                         \
		(*list) = tmp;                                                                       \
	}                                                                                        \
                                                                                             \
	size_t FUNC_DECL(LIST_NAME, _size)(LIST_NAME *list) {									 \
		void *last = list;                                                                   \
		size_t size = 0;                                                                     \
                                                                                             \
		if (list == NULL) {                                                                  \
			return (size);                                                                   \
		}                                                                                    \
		while (list->next != last) {                                                         \
			size++;                                                                          \
			list = list->next;                                                               \
		}                                                                                    \
		return (size + 1);                                                                   \
	}                                                                                        \
                                                                                             \
	LIST_NAME *FUNC_DECL(LIST_NAME, _front)(LIST_NAME *list) {								 \
		return (list->next);                                                                 \
	}                                                                                        \
                                                                                             \
	LIST_NAME *FUNC_DECL(LIST_NAME, _back)(LIST_NAME *list) {								 \
		return (list);                                                                       \
	}                                                                                        \
                                                                                             \
	bool FUNC_DECL(LIST_NAME, _empty)(LIST_NAME *list) {									 \
		return (list == NULL ? true : false);                                                \
	}                                                                                        \
                                                                                             \
	void FUNC_DECL(LIST_NAME, _free)(LIST_NAME **list) {									 \
		LIST_NAME *last = *list;                                                             \
                                                                                             \
		if (*list == NULL) {																 \
			return;																			 \
		}																					 \
		while ((*list)->next != last) {                                                      \
			LIST_NAME *tmp = *list;                                                          \
			*list = (*list)->next;                                                           \
			free(tmp);                                                                       \
		}                                                                                    \
		free(*list);                                                                         \
		*list = NULL;                                                                        \
	}                                                                                        \
                                                                                             \
	void FUNC_DECL(LIST_NAME, _free_cb)(LIST_NAME **list, void (*cb)(LIST_NAME *)) {		 \
		LIST_NAME *last = *list;                                                             \
                                                                                             \
		while ((*list)->next != last) {                                                      \
			LIST_NAME *tmp = *list;                                                          \
			*list = (*list)->next;                                                           \
			cb(tmp);                                                                         \
		}                                                                                    \
		cb(*list);                                                                           \
		*list = NULL;                                                                        \
	}                                                                                        \
// End List

// Hashmap
#include <stdint.h>
#include <string.h>

#define APOLLO_HASHMAP_INIT_BUCKET_NBR 10

static int hash_4B(uint32_t k) {
	int index = k * 5;

	index <<= 2;
	index ^= k;
	return (index);
}

static int hash_8B(uint64_t k) {
	int index = k * 5;

	index ^= k;
	index <<= 2;
	index ^= k >> 2;
	return (index);
}

static int hash(void *key, size_t type_size, size_t nbr_bucket) {
	if (type_size < 8) {
		uint32_t k = 0;
		memcpy(&k, key, type_size);
		return (hash_4B(k) % nbr_bucket);
	}
	uint64_t k = 0;
	memcpy(&k, key, sizeof(uintptr_t));
	return (hash_8B(k) % nbr_bucket);
}

#define HASHMAP_DECL(HASHMAP_NAME, HASHMAP_KEY_TYPE, HASHMAP_VALUE_TYPE) _HASHMAP_DECL(HASHMAP_NAME, HASHMAP_KEY_TYPE, HASHMAP_VALUE_TYPE, CAT(HASHMAP_NAME, Bucket), CAT(HASHMAP_NAME, List))

#define _HASHMAP_DECL(HASHMAP_NAME, HASHMAP_KEY_TYPE, HASHMAP_VALUE_TYPE, HASHMAP_BUCKET, HASHMAP_LIST)				  \
																													  \
	typedef struct HASHMAP_BUCKET {																					  \
		HASHMAP_KEY_TYPE key;                                                                                         \
		HASHMAP_VALUE_TYPE data;                                                                                      \
		struct HASHMAP_BUCKET *next;																				  \
	} HASHMAP_BUCKET;																								  \
																													  \
	typedef struct HASHMAP_NAME {                                                                                     \
		HASHMAP_BUCKET **bucket;																					  \
		HASHMAP_BUCKET *free_list;																					  \
		size_t nbr_bucket;																							  \
		size_t nbr_stored_ele;																						  \
	} HASHMAP_NAME;                                                                                                   \
																													  \
	HASHMAP_NAME FUNC_DECL(HASHMAP_NAME, _init)();																	  \
	void FUNC_DECL(HASHMAP_NAME, _push)(HASHMAP_NAME *hmap, HASHMAP_KEY_TYPE key, HASHMAP_VALUE_TYPE data);			  \
	HASHMAP_VALUE_TYPE FUNC_DECL(HASHMAP_NAME, _get)(HASHMAP_NAME *hmap, HASHMAP_KEY_TYPE key);						  \
	void FUNC_DECL(HASHMAP_NAME, _remove)(HASHMAP_NAME *hmap, HASHMAP_KEY_TYPE key);								  \
	void FUNC_DECL(HASHMAP_NAME, _free)(HASHMAP_NAME *hmap);														  \
	size_t FUNC_DECL(HASHMAP_NAME, _size)(HASHMAP_NAME *hmap);														  \
	float FUNC_DECL(HASHMAP_NAME, _load_factor)(HASHMAP_NAME *hmap);												  \
	size_t FUNC_DECL(HASHMAP_NAME, _bucket_nbr)(HASHMAP_NAME *hmap);												  \

#define HASHMAP_IMPL(HASHMAP_NAME, HASHMAP_KEY_TYPE, HASHMAP_VALUE_TYPE) _HASHMAP_IMPL(HASHMAP_NAME, HASHMAP_KEY_TYPE, HASHMAP_VALUE_TYPE, CAT(HASHMAP_NAME, Bucket))

#define _HASHMAP_IMPL(HASHMAP_NAME, HASHMAP_KEY_TYPE, HASHMAP_VALUE_TYPE, HASHMAP_BUCKET)							  \
																													  \
	static void push_front_entry(HASHMAP_BUCKET **list, HASHMAP_BUCKET *node) {										  \
		node->next = *list;																							  \
		*list = node;																								  \
	}																												  \
																													  \
	static void pop_entry(HASHMAP_BUCKET **list, HASHMAP_BUCKET *node, HASHMAP_BUCKET *prev) {						  \
		if (*list == node) {																						  \
			*list = (*list)->next;																					  \
			return;																									  \
		}																											  \
		prev->next = node->next;																					  \
		node->next = NULL;																							  \
	}																												  \
																													  \
	HASHMAP_NAME FUNC_DECL(HASHMAP_NAME, _init)() {																	  \
		HASHMAP_NAME hmap;																							  \
																													  \
		hmap.nbr_bucket = APOLLO_HASHMAP_INIT_BUCKET_NBR;															  \
		hmap.nbr_stored_ele = 0;																					  \
		hmap.free_list = NULL;																						  \
		hmap.bucket = calloc(hmap.nbr_bucket, sizeof(HASHMAP_BUCKET *));											  \
		return (hmap);																								  \
	}																												  \
																													  \
	void FUNC_DECL(HASHMAP_NAME, _push)(HASHMAP_NAME *hmap, HASHMAP_KEY_TYPE key, HASHMAP_VALUE_TYPE data) {		  \
		int index = hash((void *)&key, sizeof(HASHMAP_KEY_TYPE), hmap->nbr_bucket);									  \
		HASHMAP_BUCKET **bucket = &hmap->bucket[index];																  \
		HASHMAP_BUCKET *entry;																						  \
																													  \
		if (hmap->free_list != NULL) {																				  \
			entry = hmap->free_list;																				  \
			hmap->free_list = entry->next;																			  \
		} else {																									  \
			entry = malloc(sizeof(HASHMAP_BUCKET));																	  \
		}																											  \
		entry->key = key;																							  \
		entry->data = data;																							  \
		push_front_entry(bucket, entry);																			  \
		hmap->nbr_stored_ele++;																						  \
	}                                                                                                                 \
                                                                                                                      \
	HASHMAP_VALUE_TYPE FUNC_DECL(HASHMAP_NAME, _get)(HASHMAP_NAME *hmap, HASHMAP_KEY_TYPE key) {					  \
		int index = hash((void *)&key, sizeof(HASHMAP_KEY_TYPE), hmap->nbr_bucket);									  \
		HASHMAP_BUCKET *entries = hmap->bucket[index];																  \
																													  \
		while (entries->key != key) {																				  \
			entries = entries->next;																				  \
		}																											  \
		return (entries->data);																						  \
	}                                                                                                                 \
																													  \
	void FUNC_DECL(HASHMAP_NAME, _remove)(HASHMAP_NAME *hmap, HASHMAP_KEY_TYPE key) {								  \
		int index = hash((void *)&key, sizeof(HASHMAP_KEY_TYPE), hmap->nbr_bucket);									  \
		HASHMAP_BUCKET **bucket = &hmap->bucket[index];																  \
		HASHMAP_BUCKET *entries = *bucket;																			  \
		HASHMAP_BUCKET *prev = *bucket;																				  \
																													  \
		while (entries->key != key) {																				  \
			prev = entries;																							  \
			entries = entries->next;																				  \
		}																											  \
		pop_entry(bucket, entries, prev);																			  \
		push_front_entry(&hmap->free_list, entries);																  \
		hmap->nbr_stored_ele--;																						  \
	}																												  \
																													  \
	void FUNC_DECL(HASHMAP_NAME, _free)(HASHMAP_NAME *hmap) {														  \
		for (size_t i = 0; i < hmap->nbr_bucket; i++) {																  \
			HASHMAP_BUCKET *entries = hmap->bucket[i];																  \
			while (entries != NULL) {																				  \
				HASHMAP_BUCKET *tmp = entries;																		  \
				entries = entries->next;																			  \
				free(tmp);																							  \
			}																										  \
		}																											  \
		free(hmap->bucket);																							  \
		hmap->bucket = NULL;																						  \
	}																												  \
																													  \
	void FUNC_DECL(HASHMAP_NAME, _rehash)(HASHMAP_NAME *hmap) {														  \
		size_t new_bucket_nbr = hmap->nbr_bucket * 2;																  \
		printf("Rehashing\n");																						  \
		hmap->bucket = realloc(hmap->bucket, new_bucket_nbr * sizeof(HASHMAP_BUCKET *));							  \
		for (size_t i = hmap->nbr_bucket; i < new_bucket_nbr; i++) {												  \
			hmap->bucket[i] = NULL;																					  \
		}																											  \
		for (size_t i = 0; i < hmap->nbr_bucket; i++) {																  \
			HASHMAP_BUCKET *entries = hmap->bucket[i];																  \
			HASHMAP_BUCKET *prev = entries;																			  \
			while (entries != NULL) {																				  \
				int new_index = hash((void *)&entries->key, sizeof(HASHMAP_KEY_TYPE), new_bucket_nbr);				  \
				if (new_index == i) {																				  \
					prev = entries;																					  \
					entries = entries->next;																		  \
					continue;																						  \
				}																									  \
				printf("New %zu -> %d, Key %d\n", i, new_index, prev->key);											  \
				pop_entry(&hmap->bucket[i], entries, prev);															  \
				push_front_entry(&hmap->bucket[new_index], entries);												  \
				prev = entries;																						  \
				entries = entries->next;																			  \
			}																										  \
		}																											  \
		hmap->nbr_bucket = new_bucket_nbr;																			  \
	}																												  \
																													  \
	void FUNC_DECL(HASHMAP_NAME, _print)(HASHMAP_NAME *hmap) {														  \
		for (size_t i = 0; i < hmap->nbr_bucket; i++) {																  \
			HASHMAP_BUCKET *entries = hmap->bucket[i];																  \
			printf("Bucket %zu:", i);																				  \
			while (entries != NULL) {																				  \
				printf(" [%d -> %d]", entries->key, entries->data);													  \
				entries = entries->next;																			  \
			}																										  \
			printf("\n");																							  \
		}																											  \
	}																												  \
																													  \
	inline float FUNC_DECL(HASHMAP_NAME, _load_factor)(HASHMAP_NAME *hmap) {										  \
		return (hmap->nbr_stored_ele / (float)hmap->nbr_bucket);													  \
	}																												  \
																													  \
	inline size_t FUNC_DECL(HASHMAP_NAME, _size)(HASHMAP_NAME *hmap) {												  \
		return (hmap->nbr_stored_ele);																				  \
	}																												  \
																													  \
	inline size_t FUNC_DECL(HASHMAP_NAME, _bucket_nbr)(HASHMAP_NAME *hmap) {										  \
		return (hmap->nbr_bucket);																					  \
	}																												  \
// End Hashmap

