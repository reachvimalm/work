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

template<uint64_t SIZE>
struct FramingAlgo
{
	byte d_buf[SIZE];
	uint64_t d_endIdx=0;
	FramingAlgo()=default;
	void parse(string_view sv)
	{
		uint64_t incomingIdx=0;
		while(incomingIdx < sv.length())
		{ 
			uint64_t remainingCapacity = SIZE - d_endIdx;
			uint64_t tobeCopied = min(remainingCapacity, sv.length()-incomingIdx);
			memcpy(&d_buf[d_endIdx], &sv[incomingIdx], tobeCopied);
			d_endIdx+=tobeCopied;
			incomingIdx+=tobeCopied;
			uint64_t movedIdx = frameMsgs();
			if(movedIdx==0)
			{
				cout << "Discard the remaining incming buffer [" << sv.substr(incomingIdx ) << "]\n";
				if(d_endIdx == SIZE)
				{
					cout << "Also discard the stored buf [" << string_view((char*)&d_buf[0], SIZE) << "]\n";
					d_endIdx=0;
				}
				break;
			}
			memmove(&d_buf[0], &d_buf[movedIdx], d_endIdx-movedIdx);
			d_endIdx -= movedIdx;
		}

	}

	uint64_t frameMsgs()
	{
		uint64_t curIdx=0, prevIdx=0;
		while(curIdx < d_endIdx)
		{
			if((char)d_buf[curIdx] == '|')
			{
				cout << "Msgs [" << string_view((char*)&d_buf[prevIdx], curIdx - prevIdx) << "]\n";
				++curIdx;
				prevIdx = curIdx;
			}
			else
			{
				++curIdx;
			}
		}
		return prevIdx;
	}
};

int main()
{
// Initial chunk (ends mid-message on "p=yu")
std::string_view ref1 = "A=45;B=23;c=dfd|L=df;M=ds332|";
//const std::string ref1 = "A=45;B=23;c=dfd|L=df;M=ds332|p=yu";

// Continues "p=yu" -> "p=yuio;Q=99|", then starts a new message that splits mid-key ("X_")
const std::string ref2 = "io;Q=99|R=10;S=20|X_";

// Completes key "X_TAG=alpha", followed by complete messages, then splits right after '='
const std::string ref3 = "TAG=alpha;Y=77|Z=0;W=12.5|K=";

// Completes value "K=999", splits right on ';' before next field
const std::string ref4 = "999;N=done|T=1;";

// Completes next field after ';', includes an empty message '||', and ends cleanly with '|'
const std::string ref5 = "U=2||V=final|";

	FramingAlgo<16> framing;
	framing.parse(ref1);
	framing.parse(ref5); 
const std::string badData = "A=45;B=23;c=dfdA=45;B=23;c=dfdA=45;B=23;c=dfdA=45;B=23;c=dfdA=45;B=23;c=dfdA=45;B=23;c=dfd|||||";
	framing.parse(badData);

	return 0;
}


