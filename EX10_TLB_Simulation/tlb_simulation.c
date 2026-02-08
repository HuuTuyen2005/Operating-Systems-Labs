#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define PAGE_BITS 4
#define PAGE_COUNT (1 << PAGE_BITS)  
#define FRAME_COUNT 16               
#define TLB_SIZE 4
#define ACCESS_COUNT 1000

typedef struct {
    int page;
    int frame;
    int valid;
} TLBEntry;

int page_table[PAGE_COUNT];
TLBEntry tlb[TLB_SIZE];
int fifo_ptr = 0;

void shuffle(int *arr, int n) {
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int tmp = arr[i];
        arr[i] = arr[j];
        arr[j] = tmp;
    }
}

void init_page_table() {
    int frames[FRAME_COUNT];

    for (int i = 0; i < FRAME_COUNT; i++)
        frames[i] = i;

    shuffle(frames, FRAME_COUNT);

    for (int i = 0; i < PAGE_COUNT; i++)
        page_table[i] = frames[i];
}

void init_tlb() {
    for (int i = 0; i < TLB_SIZE; i++)
        tlb[i].valid = 0;
}

int tlb_lookup(int page) {
    for (int i = 0; i < TLB_SIZE; i++) {
        if (tlb[i].valid && tlb[i].page == page)
            return tlb[i].frame;   // HIT
    }
    return -1; // MISS
}

void tlb_insert(int page, int frame) {
    tlb[fifo_ptr].page  = page;
    tlb[fifo_ptr].frame = frame;
    tlb[fifo_ptr].valid = 1;
    fifo_ptr = (fifo_ptr + 1) % TLB_SIZE;
}

int main() {
    int hit = 0, miss = 0;

    srand(time(NULL));

    init_page_table();
    init_tlb();

    printf("=== PAGE TABLE (1-1 mapping) ===\n");
    for (int i = 0; i < PAGE_COUNT; i++) {
        printf("Page %2d -> Frame %2d\n", i, page_table[i]);
    }

    printf("\n=== BAT DAU MO PHONG ===\n");

    for (int i = 0; i < ACCESS_COUNT; i++) {
        int page = rand() % PAGE_COUNT;
        int frame;

        frame = tlb_lookup(page);
        if (frame != -1) {
            printf("Access %4d: Page %2d -> TLB HIT\n", i + 1, page);
            hit++;
        } else {
            frame = page_table[page];
            printf("Access %4d: Page %2d -> TLB MISS\n", i + 1, page);
            tlb_insert(page, frame);
            miss++;
        }
    }

    printf("\n=== THONG KE ===\n");
    printf("Total Accesses : %d\n", ACCESS_COUNT);
    printf("TLB HIT        : %d\n", hit);
    printf("TLB MISS       : %d\n", miss);
    printf("Hit Rate       : %.2f%%\n",
           (float)hit / ACCESS_COUNT * 100.0);

    return 0;
}
