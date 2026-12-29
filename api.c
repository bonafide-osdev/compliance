//              ---- api.c ----
// this source code (making up part of the complaince tester)
// is copyright 2007-2008 Scott Parlane, ALL RIGHTS RESERVED
// this code is covered by the BGL (BFOS Global License)

// this section tests compliance with the BFOS API specs.
// basically just the system calls.

#include "extra/diag.h"

#include "tests.h"

int api_run_tests(void){
	int failed_tests = 0;
	printf("Memory functions ....\n");
	failed_tests += api_osmem_tests();
	printf("IPC functions ....\n");
	failed_tests += api_osipc_tests();
	printf("Thread functions ....\n");
	failed_tests += api_osthread_tests();
	return failed_tests;
}
