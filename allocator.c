#include <stdio.h>
#include "allocator.h"
#define USER_DATA 10


typedef struct Chunk{
	struct Chunk *next;
}Chunk;

typedef struct Block{
	size_t chunk_size;
	Chunk *free_head;
}Block;

void heap_set_chunks();
static int init = 0;

static unsigned char heap[CAPACITY];
static Block block = {sizeof(Chunk)+USER_DATA,  NULL};

void heap_set_chunks(){
	int used = 0;
	Chunk *aux = (Chunk *)(heap + used);
	used += block.chunk_size;
	Chunk *head  = aux;
	do{
		aux->next = (Chunk *)(heap + used);;
		aux = aux->next;
		used += block.chunk_size;
	}while(used + block.chunk_size <= CAPACITY);
	block.free_head = head;
	aux->next = NULL;
 }

void free_lib(void* ptr){
	//apenas lo voy a hacer
	Chunk *aux = block.free_head;

	Chunk *tmp = ((Chunk *)ptr) - 1;
	tmp->next=aux;
	block.free_head=tmp;
}
	
void* malloc_lib() {	
	if(init == 0) {
		heap_set_chunks();
		init++;
	}
	if(block.free_head == NULL) return NULL;
	void* mem;
	Chunk *tmp = block.free_head;
	block.free_head = tmp->next;
	mem = (void *)(tmp + 1);
	return mem;
}
