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

struct FH
{
	template<typename T>
	void onPacket(this T&& ptr, const char *data)
	{
		ptr.onPacketImpl(data);
	}

};

struct ItchFH: FH
{
	void onPacketImpl(const char *data)
	{
		cout << data << "\n";
	}
};

struct PillarFH: FH
{
	void onPacketImpl(const char *data)
	{
		cout << data << "\n";
	}
};

int main()
{
	ItchFH fh1;
	ItchFH *fh3= new ItchFH();
	PillarFH fh2;
	fh1.onPacket("itch data");
	fh3->onPacket("itch data dynamic");
	fh2.onPacket("pillar data");
	return 0;
}

