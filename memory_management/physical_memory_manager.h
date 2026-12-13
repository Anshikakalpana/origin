#ifndef PHYSICAL_MEMORY_MANAGER
#define PHYSICAL_MEMORY_MANAGER

void pmm_init();
int alloc_page();
void free_page(int page_number);

#endif
