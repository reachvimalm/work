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
struct MyExFraming
{
	byte d_buf[SIZE];
	uint64_t d_bufStart=0;
	uint64_t d_bufEnd=0;
	void parseData(const string& pkt1)
	{
		static_assert(SIZE);
		uint64_t availCapacity=SIZE - d_bufEnd;
		uint64_t incomingidx=0;
		while(incomingidx < pkt1.length())
		{
			uint64_t tobeCopied = min(pkt1.length()- incomingidx, availCapacity); 
			memcpy(&d_buf[d_bufEnd], &pkt1[incomingidx], tobeCopied);
			incomingidx+=tobeCopied;
			d_bufEnd+=tobeCopied;
			uint64_t movedIdx = frameMsgs();
			if(movedIdx == 0)
			{
				if(incomingidx < pkt1.length())
				{
					cout << "Pkt discarded [" << pkt1.substr(incomingidx) << "]\n";
				}
				break;
			}
			uint64_t tobeMoved = d_bufEnd-movedIdx;
			cout  << "To be moved " << tobeMoved << "\n";
			if(tobeMoved !=0)
			{
				memmove(&d_buf[0], &d_buf[movedIdx], tobeMoved);
			}
			d_bufEnd -=movedIdx;
			availCapacity=SIZE - d_bufEnd;
		};
	}
	uint64_t frameMsgs()
	{
		uint64_t movingIdx=d_bufStart, prevIdx=d_bufStart;
		while(movingIdx < d_bufEnd)
		{
			if ((char)d_buf[movingIdx] == '|')
			{
				++movingIdx;
				cout << "msg " << string_view((char*)&d_buf[prevIdx], movingIdx-prevIdx) << "\n";
				prevIdx = movingIdx;
			}
			else
			{
				++movingIdx;
			}
		}
		return prevIdx;
	}
};

int main()
{
// Initial chunk (ends mid-message on "p=yu")
const std::string ref1 = "A=45;B=23;c=dfd|L=df;M=ds332|";
//const std::string ref1 = "A=45;B=23;c=dfd|L=df;M=ds332|p=yu";

// Continues "p=yu" -> "p=yuio;Q=99|", then starts a new message that splits mid-key ("X_")
const std::string ref2 = "io;Q=99|R=10;S=20|X_";

// Completes key "X_TAG=alpha", followed by complete messages, then splits right after '='
const std::string ref3 = "TAG=alpha;Y=77|Z=0;W=12.5|K=";

// Completes value "K=999", splits right on ';' before next field
const std::string ref4 = "999;N=done|T=1;";

// Completes next field after ';', includes an empty message '||', and ends cleanly with '|'
const std::string ref5 = "U=2||V=final|";

	MyExFraming<16> framing;
	framing.parseData(ref1);/*
	framing.parseData(ref2);
	framing.parseData(ref3);
	framing.parseData(ref4);
	framing.parseData(ref5); 
const std::string badData = "A=45;B=23;c=dfdA=45;B=23;c=dfdA=45;B=23;c=dfdA=45;B=23;c=dfdA=45;B=23;c=dfdA=45;B=23;c=dfd|||||";
	framing.parseData(badData);*/
	return 0;
}
