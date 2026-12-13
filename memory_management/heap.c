#include "heap.h"
#include "physical_memory_manager.h"

struct memory_block *head=0;

#define HEADER ((int)sizeof(struct memory_block))
#define MAX_ALLOC (4096 - HEADER)

static void split(struct memory_block *b, int size) {
    if (b->size < size + HEADER + 4) return;
    struct memory_block *rest = (struct memory_block *)((char *)(b + 1) + size);
    rest->size = b->size - size - HEADER;
    rest->free = 1;
    rest->next = b->next;
    b->size = size;
    b->next = rest;
}

int kmalloc(int size){

    if (size <= 0 || size > MAX_ALLOC) return -1;
    size = (size + 3) & ~3;

    struct memory_block *temp = head;
    struct memory_block *last = 0;

    while (temp != 0) {
        if (temp->free && temp->size >= size) {
            split(temp, size);
            temp->free = 0;
            return (int) (temp + 1);
        }
        last = temp;
        temp = temp->next;
    }

    int new_page = alloc_page();
    if (new_page == -1) return -1;

    struct memory_block *new_memory_block = (struct memory_block *) (new_page * 4096);
    new_memory_block->size = 4096 - sizeof(struct memory_block);
    new_memory_block->free = 0;
    new_memory_block->next = 0;

    if (head == 0) {
        head = new_memory_block;
    } else {
        last->next = new_memory_block;
    }
            new_memory_block->size = MAX_ALLOC;
    split(new_memory_block, size);
new_memory_block->free = 0;
    return (int) (new_memory_block + 1);
}

void kfree(int ptr) {
    struct memory_block *b = ((struct memory_block *) ptr) - 1;
    b->free = 1;
    struct memory_block *cur = head;
while (cur && cur->next) {
    struct memory_block *n = cur->next;
    if (cur->free && n->free && (char *)(cur + 1) + cur->size == (char *)n) {
        cur->size += HEADER + n->size;
        cur->next = n->next;
    } else {
        cur = n;
    }
}
}
