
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


struct MyExFraming
{
	char d_buf[1024];
	uint64_t d_bufStart=0;
	uint64_t d_bufEnd=0;
	void parseData(const string& pkt1)
	{
		auto msgs = pkt1|views::split('|');
	}
	uint64_t frameMsgs()
	{
	}
};

int main()
{
	#include <string>

// Initial chunk (ends mid-message on "p=yu")
const std::string ref1 = "A=45;B=23;c=dfd|L=df;M=ds332|p=yu";

// Continues "p=yu" -> "p=yuio;Q=99|", then starts a new message that splits mid-key ("X_")
const std::string ref2 = "io;Q=99|R=10;S=20|X_";

// Completes key "X_TAG=alpha", followed by complete messages, then splits right after '='
const std::string ref3 = "TAG=alpha;Y=77|Z=0;W=12.5|K=";

// Completes value "K=999", splits right on ';' before next field
const std::string ref4 = "999;N=done|T=1;";

// Completes next field after ';', includes an empty message '||', and ends cleanly with '|'
const std::string ref5 = "U=2||V=final|";

	MyExFraming framing;
	framing.parseData(ref1);
	framing.parseData(ref2);
	framing.parseData(ref3);
	framing.parseData(ref4);
	framing.parseData(ref5);
	return 0;
}
