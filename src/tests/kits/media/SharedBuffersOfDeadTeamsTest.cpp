/*
 * Copyright 2027, RenkuOS contributors.
 * Distributed under the terms of the MIT License.
 * SPDX-License-Identifier: MIT
 */

/*!	Regression test: a team that was killed, crashed, or called _exit() while
	it had a BBufferGroup never gave back its entries in the list of buffers
	that all teams share. Once its 2047 places were used up, no application
	could play sound anymore until the media services were restarted.

	The test counts the free places, lets child teams die with a BSoundPlayer
	and a BBufferGroup, and counts again. Meanwhile, this team plays silence,
	and must go on doing so.

	Needs a running media_server and a sound output. Counting takes all free
	places for a moment, so other applications may fail to start playing then.
	If the test fails, the places are lost until the media services restart.

	Usage: SharedBuffersOfDeadTeamsTest [number of teams of each kind]
*/


#include <Application.h>
#include <Buffer.h>
#include <BufferGroup.h>
#include <OS.h>
#include <SoundPlayer.h>

#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>


static const int32 kBuffersPerTeam = 20;
static const bigtime_t kCleanupTimeout = 3000000;
static const bigtime_t kMaxGap = 500000;

static bigtime_t sLastCall;
static bigtime_t sLongestGap;


static void
play_silence(void* cookie, void* buffer, size_t size,
	const media_raw_audio_format& format)
{
	memset(buffer, 0, size);

	if (cookie == NULL)
		return;

	bigtime_t now = system_time();
	if (sLastCall != 0 && now - sLastCall > sLongestGap)
		sLongestGap = now - sLastCall;
	sLastCall = now;
}


/*!	Takes all free places in the list, and gives them back. */
static int32
count_free_places()
{
	void* address;
	area_id area = create_area("test buffer", &address, B_ANY_ADDRESS,
		B_PAGE_SIZE, B_NO_LOCK,
		B_READ_AREA | B_WRITE_AREA | B_CLONEABLE_AREA);
	if (area < 0)
		return area;

	int32 count = 0;
	{
		BBufferGroup group;
		buffer_clone_info info;
		info.area = area;
		info.size = B_PAGE_SIZE;
		while (group.InitCheck() == B_OK && group.AddBuffer(info) == B_OK)
			count++;
	}

	delete_area(area);
	return count;
}


/*!	Waits until at least \a expected places are free, returns their number. */
static int32
wait_for_free_places(int32 expected)
{
	bigtime_t deadline = system_time() + kCleanupTimeout;
	int32 count;
	while ((count = count_free_places()) < expected
		&& system_time() < deadline) {
		snooze(200000);
	}
	return count;
}


static int
child(const char* kind)
{
	// "app" is killed, the others leave on their own
	bool isApp = strcmp(kind, "app") == 0;
	if (isApp)
		new BApplication("application/x-vnd.RenkuOS-DeadTeamTest");

	BBufferGroup* group = new BBufferGroup(64, kBuffersPerTeam);
	if (group->InitCheck() != B_OK)
		_exit(2);

	if (strcmp(kind, "clean") == 0) {
		delete group;
		_exit(0);
	}

	BSoundPlayer* player = new BSoundPlayer("dead team", play_silence);
	if (player->InitCheck() != B_OK)
		_exit(2);
	player->SetVolume(0);
	player->Start();
	player->SetHasData(true);
	snooze(100000);

	if (isApp)
		kill(getpid(), SIGKILL);
	_exit(0);
}


/*!	Runs this program as a child of the given kind, and waits for its end.
	Returns whether it got its buffers.
*/
static bool
run_child(const char* self, const char* kind)
{
	pid_t pid = fork();
	if (pid < 0)
		return false;
	if (pid == 0) {
		execl(self, self, "--child", kind, (char*)NULL);
		_exit(127);
	}

	int status;
	if (waitpid(pid, &status, 0) != pid)
		return false;
	return WIFSIGNALED(status) ? WTERMSIG(status) == SIGKILL
		: WEXITSTATUS(status) == 0;
}


static bool
test_teams(const char* self, const char* kind, int32 teams, int32 freeBefore)
{
	for (int32 i = 0; i < teams; i++) {
		if (!run_child(self, kind)) {
			printf("FAIL: \"%s\" team %d got no buffers\n", kind, (int)i + 1);
			return false;
		}
	}

	// The media_server isn't told about the end of a team without a
	// BApplication, it cleans up when the next team comes.
	if (strcmp(kind, "app") != 0)
		run_child(self, "clean");

	int32 freeAfter = wait_for_free_places(freeBefore);
	bool passed = freeAfter >= freeBefore;
	printf("%s: %d \"%s\" teams died, free places: %d before, %d after\n",
		passed ? "ok" : "FAIL", (int)teams, kind, (int)freeBefore,
		(int)freeAfter);
	return passed;
}


int
main(int argc, char** argv)
{
	if (argc > 2 && strcmp(argv[1], "--child") == 0)
		return child(argv[2]);

	int32 teams = argc > 1 ? atoi(argv[1]) : 10;

	BApplication app("application/x-vnd.RenkuOS-SharedBuffersOfDeadTeamsTest");

	BSoundPlayer player("living team", play_silence, NULL, &app);
	if (player.InitCheck() != B_OK) {
		printf("SKIP: cannot play sound: %s\n", strerror(player.InitCheck()));
		return 0;
	}
	player.SetVolume(0);
	player.Start();
	player.SetHasData(true);

	int32 freeBefore = count_free_places();
	bool passed = freeBefore > 0
		&& test_teams(argv[0], "app", teams, freeBefore)
		&& test_teams(argv[0], "no-app", teams, freeBefore);

	bigtime_t sinceLastCall = system_time() - sLastCall;
	bool played = sLastCall != 0 && sLongestGap < kMaxGap
		&& sinceLastCall < kMaxGap;
	printf("%s: longest gap between two buffers played meanwhile: %.1f ms\n",
		played ? "ok" : "FAIL", sLongestGap / 1000.0);

	player.Stop();

	printf("%s\n", passed && played ? "PASS" : "FAIL");
	return passed && played ? 0 : 1;
}
