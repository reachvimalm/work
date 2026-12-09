#include <iostream>
#include <set>
#include <spanstream>
#include <cstring>
#include <vector>
#include <unordered_map>
#include <stdint.h>
#include <optional>
#include <list>
#include <iterator>
#include <algorithm>
#include <memory>
#include <atomic>
#include <assert.h>
#include <ranges>
#include <fstream>
#include <type_traits>
#include <queue>
using namespace std;

struct KMerge
{
	vector<queue<int64_t>> k_streams;
	void sortThem()
	{
		priority_queue<int64_t, vector<int64_t>,greater<int64_t>> myheap;
		int64_t lowestItem=-999999999;
			while(true)
			{
				bool allstreamsEmpty=true;;
			int64_t streamCount=k_streams.size();
			while(--streamCount>=0)
			{
				if(k_streams[streamCount].size() == 0)
				{
					continue;
				}
				allstreamsEmpty=false;;
				myheap.push(k_streams[streamCount].front());
				k_streams[streamCount].pop();
				/*if(k_streams[streamCount].size() == 0)
				{
					k_streams[streamCount].pop();
				}*/ 
			}
			if(allstreamsEmpty)
			{
			while(myheap.empty() == false)
			{
			cout << "element " << myheap.top() << "\n";
			myheap.pop();
			}
				break;
			}
			else
			{
			cout << "single element " << myheap.top() << "\n";
			myheap.pop();
			}
			}
	}
};


int main()
{
	vector<queue<int64_t>> streams=
	{
		std::queue<int64_t>(std::deque<int64_t>{1,5,7,8,9,12,15,17}),
		std::queue<int64_t>(std::deque<int64_t>{3,5,7,8,9,23,78,90}),
		std::queue<int64_t>(std::deque<int64_t>{12,789,987,988,989,990}),
		std::queue<int64_t>(std::deque<int64_t>{-45,-23,-1,56,78,99})
	};
	KMerge mymerge;
	mymerge.k_streams=streams;
	mymerge.sortThem();
	return 0;
}
