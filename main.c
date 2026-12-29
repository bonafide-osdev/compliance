//              ---- main.c ----
// this source code (making up part of the complaince tester)
// is copyright 2007-2008 Scott Parlane, ALL RIGHTS RESERVED
// this code is covered by the BGL (BFOS Global License)

// this program is designed to test compliance with BFOS specs
// please enable the spec you wish to test below

// if a code/feature set passes all these tests it does not mean
// that it is perfect, however it means it is not affected by
// any known bugs, please test as often as possible.

#include "sys/os.h"
#include "extra/diag.h"

#include "tests.h"

int main(void){
	int failed_tests = 0;
	set_description("compliance");
	printf("Welcome to Compliance testing ....\n");
	printf("Entering API testing...\n");
	failed_tests += api_run_tests();
	printf("Compliance testing complete: %i tests failed\n", failed_tests);
	return failed_tests;
}
