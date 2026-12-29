//              ---- api-os-mem.c ----
// this source code (making up part of the complaince tester)
// is copyright 2007-2008 Scott Parlane, ALL RIGHTS RESERVED
// this code is covered by the BGL (BFOS Global License)

#include "sys/os.h"
#include "extra/diag.h"

#include "tests.h"

#define PAGE 0x1000
#define BIGGEST ((size_t)1 << 30)
#define BLOCKS 0x100
#define ENOUGH ((size_t)0x40000) // there's always this much, on any machine that we can start on

// quick test of balloc/bunalloc/palloc
static bool osmem_general(void){
	void *addr;
	for(size_t size = PAGE; size <= BIGGEST; size += size){
		addr = balloc(size);
		if(addr == NULL){
			if(size > ENOUGH){
				break; // (it can refuse what it hasn't got. The rest still has to work)
			}
			printf("OS-MEM: General, failed allocation at size = 0x%lx bytes\n", (unsigned long)size);
			return false;
		}
		if(!bunalloc((pointer)addr, size)){
			printf("OS-MEM: General, failed release at size = 0x%lx bytes, address = %p\n", (unsigned long)size, addr);
			return false;
		}
	}
	pointer paddr = 0x1000;
	while((addr = palloc(paddr, PAGE)) == NULL && paddr < 0xA0000){
		paddr += PAGE;
	}
	if(addr == NULL){
		printf("OS-MEM: General, failed to allocate a block of memory at any physical address up to 0xA0000\n");
		return false;
	}
	if(!bunalloc((pointer)addr, PAGE)){
		printf("OS-MEM: General, failed to free the memory allocated by palloc addr = %p\n", addr);
		return false;
	}
	return true;
}

// Allocate lots of blocks, then free every second one, and then the others. Says
// where they were
static bool allocate_lots(void **blocks, size_t size, pointer *start, pointer *end){
	*start = ~(pointer)0;
	*end = 0;
	for(int i = 0; i < BLOCKS; i++){
		blocks[i] = balloc(size);
		if(blocks[i] == NULL){
			printf("OS-MEM: Realloc, failed to allocate block 0x%x of 0x%lx bytes\n", i, (unsigned long)size);
			while(--i >= 0){
				bunalloc((pointer)blocks[i], size);
			}
			return false;
		}
		const pointer b = (pointer)blocks[i];
		*start = (b < *start) ? b : *start;
		*end = (b + size > *end) ? b + size : *end;
	}
	for(int first = 0; first < 2; first++){
		for(int i = first; i < BLOCKS; i += 2){
			if(!bunalloc((pointer)blocks[i], size)){
				printf("OS-MEM: Realloc, failed to un-allocate block 0x%x at %p\n", i, blocks[i]);
				return false;
			}
		}
	}
	return true;
}

// test if the auto-merge works: bigger blocks go where the smaller ones were
static bool osmem_realloc(void){
	pointer as, ae, bs, be;
	void **blocks = balloc(BLOCKS * sizeof(void *));
	if(blocks == NULL){
		printf("OS-MEM: Realloc, failed to allocate address pool\n");
		return false;
	}
	bool ok = allocate_lots(blocks, PAGE, &as, &ae) && allocate_lots(blocks, 2 * PAGE, &bs, &be);
	bunalloc((pointer)blocks, BLOCKS * sizeof(void *));
	if(ok && bs >= ae){
		printf("OS-MEM: Realloc, what was freed isn't used again (0x%lx to 0x%lx, then 0x%lx to 0x%lx)\n", (unsigned long)as, (unsigned long)ae, (unsigned long)bs, (unsigned long)be);
		return false;
	}
	return ok;
}

// test if virt_copy works: both are the same memory after it
static bool osmem_vcopy(void){
	const size_t size = 4 * PAGE;
	const int words = size / sizeof(pointer);
	volatile pointer *a = balloc(size);
	volatile pointer *b = balloc(size);
	if(a == NULL || b == NULL){
		printf("OS-MEM: VCopy, failed to allocate block(s) for virt_copy test\n");
		return false;
	}
	for(int i = 0; i < words; i++){
		a[i] = b[i] = 0xAA55AA55;
	}
	if(!virt_copy((pointer)a, (pointer)b, size)){
		printf("OS-MEM: VCopy, virt_copy failed\n");
		return false;
	}
	for(int i = 0; i < words; i++){
		a[i] = 0x55AA0000 + i;
	}
	for(int i = 0; i < words; i++){
		if(a[i] != b[i]){
			printf("OS-MEM: VCopy, virt_copy has failed @ 0x%x, 0x%lx != 0x%lx\n", i, (unsigned long)a[i], (unsigned long)b[i]);
			return false;
		}
	}
	return bunalloc((pointer)a, size) && b[1] == 0x55AA0001 && bunalloc((pointer)b, size);
}

// check what happens with invalid arguments
static bool osmem_invalid(void){
	// test with out of bounds addresses
	if(bunalloc(0, PAGE)){
		printf("OS-MEM: Invalid, bunalloc on NULL worked\n");
		return false;
	}
	if(bunalloc(-(pointer)2, PAGE)){
		printf("OS-MEM: Invalid, bunalloc on the last address worked\n");
		return false;
	}
	// test double free
	pointer a = (pointer)balloc(PAGE);
	if(a == 0){
		printf("OS-MEM: Invalid, balloc failed\n");
		return false;
	}
	if(!bunalloc(a, PAGE)){
		printf("OS-MEM: Invalid, bunalloc failed\n");
		return false;
	}
	if(bunalloc(a, PAGE)){
		printf("OS-MEM: Invalid, bunalloc worked twice\n");
		return false;
	}
	return true;
}

// run all the above tests
int api_osmem_tests(void){
	return !osmem_general() + !osmem_realloc() + !osmem_vcopy() + !osmem_invalid();
}
