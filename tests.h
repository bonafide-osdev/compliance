//              ---- tests.h ----
// this source code (making up part of the complaince tester)
// is copyright 2007-2008 Scott Parlane
// SPDX-License-Identifier: GPL-3.0-only

#ifndef tests_h
#define tests_h

// Each of these returns how many tests failed
int api_run_tests(void);
int api_osmem_tests(void);
int api_osipc_tests(void);
int api_osthread_tests(void);

#endif
