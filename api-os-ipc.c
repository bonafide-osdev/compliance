//              ---- api-os-ipc.c ----
// this source code (making up part of the complaince tester)
// is copyright 2007-2008 Scott Parlane, ALL RIGHTS RESERVED
// this code is covered by the BGL (BFOS Global License)

#include "string.h"
#include "sys/os.h"
#include "extra/diag.h"

#include "tests.h"

// Receive from any cap (without waiting), and check who it's from and how much it is
static bool any_is(cap_id who, size_t size, char *data, size_t max){
	cap_id from = { CAP_ALL };
	return ipc_recv(&from, data, max, NULL, 0, false) == size && from.id == who.id;
}

// send messages to ourself
static bool osipc_general(void){
	const char first[] = "the first message", second[] = "and another one";
	char got[64];
	cap_id caps[2];
	if(!create_cap((cap_id){ 0 }, caps)){
		printf("OS-IPC: General, failed to create a cap for ourself\n");
		return false;
	}
	if(!ipc_reply(caps[0], (void *)first, sizeof(first), NULL, 0) || !ipc_reply(caps[0], (void *)second, sizeof(second), NULL, 0)){
		printf("OS-IPC: General, failed to send\n");
		return false;
	}
	if(!any_is(caps[1], sizeof(first), got, sizeof(got)) || memcmp(got, first, sizeof(first)) != 0){
		printf("OS-IPC: General, the first message is wrong\n");
		return false;
	}
	// The end of a message that there isn't room for is for the next time
	if(!any_is(caps[1], 4, got, 4) || !any_is(caps[1], sizeof(second) - 4, got + 4, sizeof(got) - 4) || memcmp(got, second, sizeof(second)) != 0){
		printf("OS-IPC: General, a message in 2 parts is wrong\n");
		return false;
	}
	if(!any_is((cap_id){ CAP_ALL }, 0, got, sizeof(got))){
		printf("OS-IPC: General, there's a message that wasn't sent\n");
		return false;
	}
	return cap_destroy(caps[0]) && cap_destroy(caps[1]);
}

// when an end is destroyed, the other's told about it: once, and after its messages
static bool osipc_destroy(void){
	char data = 'x';
	cap_id caps[2];
	if(!create_cap((cap_id){ 0 }, caps) || !ipc_reply(caps[0], &data, 1, NULL, 0) || !cap_destroy(caps[0])){
		printf("OS-IPC: Destroy, failed to send and destroy\n");
		return false;
	}
	if(!any_is(caps[1], 1, &data, 1)){
		printf("OS-IPC: Destroy, what was sent before it is lost\n");
		return false;
	}
	if(!any_is(caps[1], 0, &data, 1)){
		printf("OS-IPC: Destroy, we weren't told\n");
		return false;
	}
	if(!any_is((cap_id){ CAP_ALL }, 0, &data, 1)){
		printf("OS-IPC: Destroy, we were told twice\n");
		return false;
	}
	if(ipc_reply(caps[1], &data, 1, NULL, 0)){
		printf("OS-IPC: Destroy, could send to it\n");
		return false;
	}
	if(!cap_destroy(caps[1]) || cap_destroy(caps[1])){
		printf("OS-IPC: Destroy, a cap can't be destroyed once and only once\n");
		return false;
	}
	return true;
}

int api_osipc_tests(void){
	return !osipc_general() + !osipc_destroy();
}
