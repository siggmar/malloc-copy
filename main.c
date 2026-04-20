#include <stdio.h>
#include <unistd.h>

typedef struct block {
    size_t size;
    int free;
    struct block *next;
} block_t;

void *malloc_copy(size_t size);

block_t *find_free_block(size_t size);
block_t *new_block(size_t size);

block_t *head = NULL;

int main(void)
{
    int *ptr = malloc_copy(10 * sizeof(int));

    ptr[3] = 5;
    ptr[7] = 2;

    printf("Value at %p: %d\n", &ptr[3], ptr[3]);
    printf("Value at %p: %d\n", &ptr[7], ptr[7]);

    return 0;
}

void *malloc_copy(size_t size)
{
    block_t *block;

    if (head == NULL) {
        block = new_block(size);
        head = block;
    } else {
        block = find_free_block(size);

        if (block == NULL) {
            block = new_block(size);
        } else {
            block->free = 0;
        }
    }

    return block;
}

block_t *find_free_block(size_t size)
{
    block_t *cur = head;

    while (cur) {
        if (cur->free && cur->size >= size) return cur;
    }

    return NULL;
}

block_t *new_block(size_t size)
{
    block_t *block = sbrk(0); // pointer to end of heap
    block_t *new = sbrk(size * sizeof(block_t));

    // incresing heap failed
    if (new == (void *)-1) {
        return NULL;
    }

    block->size = size;
    block->free = 0;
    block->next = NULL;

    return block;
}
