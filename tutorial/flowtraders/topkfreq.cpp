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
using namespace std;

struct TopKFreq
{
	uint64_t d_k;
	using Key=uint64_t;
	using Count=uint64_t;
	unordered_map<Key, Count> d_keyLookup;
	vector<set<Key>> d_countLookup;
	TopKFreq(uint64_t freq):d_k(freq){}
	void add(uint64_t val)
	{
		++d_keyLookup[val];
		auto myIt = d_keyLookup.find(val);
		if(myIt->second !=1)
		{
			d_countLookup[myIt->second-2].erase(myIt->first);
		}
		if(d_countLookup.size() < myIt->second)
		{
			d_countLookup.resize(myIt->second);
		} 
		d_countLookup[myIt->second-1].insert(myIt->first);
	}
	void printTop()
	{
		uint64_t counts=d_countLookup.size();
		for(auto it=d_countLookup.rbegin(); it != d_countLookup.rend(); ++it)
		{
			for(auto it1:*it)
			{
				cout << "keys " << it1 << " : count " << counts << "\n";
			}
			--counts;
		}
	}
};

int main()
{
	TopKFreq freq(4);
	freq.add(4);
	freq.add(8);
	freq.add(4);
	freq.add(9);
	freq.add(8);
	freq.add(3);
	freq.add(8);
	freq.add(8);
	freq.add(8);
	freq.add(8);
	freq.printTop();
	return 0;
}
