#include <iostream>
#include <functional>
#include <set>
#include <spanstream>
#include <cstring>
#include <vector>
#include <unordered_map>
#include <stdint.h>
#include <optional>
#include <list>
#include <queue>
#include <iterator>
#include <algorithm>
#include <memory>
#include <atomic>
#include <assert.h>
#include <ranges>
#include <fstream>
#include <type_traits>
using namespace std;

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <sys/epoll.h>
#include <iostream>
#include <chrono>

#define MAX_EVENTS 10

struct MyTimer {

	int d_epfd;
    	struct epoll_event d_ev;
	MyTimer()
	{
    // 1. Create the epoll instance
    d_epfd= epoll_create1(0);
    if (d_epfd == -1) {
        perror("epoll_create1");
        return; 
    }

    // 2. Register standard input (STDIN_FILENO) as an example descriptor
    d_ev.events = EPOLLIN;
    d_ev.data.fd = STDIN_FILENO;

    if (epoll_ctl(d_epfd, EPOLL_CTL_ADD, STDIN_FILENO, &d_ev) == -1) {
        perror("epoll_ctl");
        close(d_epfd);
    }
	}
	
	using TimerCB = std::function<void(int)>;
	using CBTimer = pair<int, TimerCB>;
	struct MyTimerLess
	{
		bool operator()(const CBTimer &timer1, const CBTimer &timer2)
		{
			return timer1.first > timer2.first;
		}
	};
	priority_queue<CBTimer, vector<CBTimer>, MyTimerLess> d_timerCB;
	void registerEvent(int timeEpoch, TimerCB timerCb)
	{
		d_timerCB.push(make_pair(timeEpoch,timerCb));
	}

	void startTimer()
	{
    struct epoll_event events[MAX_EVENTS];

    printf("Waiting for input (timing out every 1 second)...\n");

    // 3. Event loop with a 1000 ms (1 second) timeout
    while (d_timerCB.empty() == false) {
        int nfds = epoll_wait(d_epfd, events, MAX_EVENTS, 1000);

        if (nfds == -1) {
            if (errno == EINTR) {
                continue; // Interrupted by a signal; retry
            }
            perror("epoll_wait");
            break;
        }
	    auto now = std::chrono::system_clock::now();
    // Seconds since epoch
    auto epoch_sec = std::chrono::duration_cast<std::chrono::seconds>(
        now.time_since_epoch()).count();
    cout << "timed [" << epoch_sec << "]\n";
		if(d_timerCB.top().first <= epoch_sec)
		{
    			cout << "Calling [" << d_timerCB.top().first << "]\n";
			d_timerCB.top().second(epoch_sec);
			 d_timerCB.pop();
		}
	}
	}

	~MyTimer()
{ 
	close(d_epfd);
}
};

int main()
{
	MyTimer tim1;
	    auto now = std::chrono::system_clock::now();
    // Seconds since epoch
    auto epoch_sec = std::chrono::duration_cast<std::chrono::seconds>(
        now.time_since_epoch()).count();
	tim1.registerEvent(epoch_sec+4, [](int time){cout << "4 sec\n";});
	tim1.registerEvent(epoch_sec+2, [](int time){cout << "2 sec\n";});
	tim1.registerEvent(epoch_sec+6, [](int time){cout << "6 sec\n";});
	tim1.startTimer();
return 0;
}
