//              ---- api-os-thread.c ----
// this source code (making up part of the complaince tester)
// is copyright 2007-2008 Scott Parlane, ALL RIGHTS RESERVED
// this code is covered by the BGL (BFOS Global License)

#include "sys/os.h"
#include "extra/diag.h"
#include "extra/threads.h"

#include "tests.h"

#define STACK 0x4000
#define TURN 50 // (these are in ms)
#define WHILE 300

static volatile cap_id counter_id = { CAP_ALL };
static volatile u32 count = 0;
static volatile bool busy = false; // count all the time, rather than each TURN

static void counter(void *param){
	(void)param;
	counter_id.id = thread_selfid().id;
	while(1){
		count++;
		if(!busy){
			thread_sleep(TURN);
		}
	}
}

// Does it count in a while ?
static bool is_counting(void){
	thread_sleep(TURN); // (it can be running on another processor until that's next tick)
	const u32 before = count;
	thread_sleep(WHILE);
	return count != before;
}

static bool pause_and_resume(const char *what){
	const cap_id id = { counter_id.id };
	if(!is_counting()){
		printf("OS-THREAD: %s, it isn't running\n", what);
		return false;
	}
	if(!thread_pause(id) || is_counting()){
		printf("OS-THREAD: %s, thread_pause does NOT work\n", what);
		return false;
	}
	if(!thread_resume(id) || !is_counting()){
		printf("OS-THREAD: %s, thread_resume does NOT work\n", what);
		return false;
	}
	return true;
}

static bool osthread_general(void){
	if(thread_selfid().id == CAP_ALL){
		printf("OS-THREAD: Gen, failed to find out thread's own ID\n");
		return false;
	}
	if(create_thread(counter, NULL, STACK).id == 0){
		printf("OS-THREAD: Gen, failed to create a new thread\n");
		return false;
	}
	for(int i = 0; counter_id.id == CAP_ALL && i < 100; i++){
		if(!thread_sleep(TURN)){
			printf("OS-THREAD: Gen, thread failed to sleep\n");
			return false;
		}
	}
	bool ok = pause_and_resume("sleeping");
	busy = true;
	ok = pause_and_resume("busy") && ok;
	const cap_id id = { counter_id.id };
	return thread_pause(id) && ok; // (it isn't needed any more)
}

int api_osthread_tests(void){
	return !osthread_general();
}
