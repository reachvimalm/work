
#include <iostream>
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

#pragma pack(push,1)
struct Header
{
	uint32_t d_id;
	uint64_t d_instid;
	uint16_t d_px;
	char d_side;
};
#pragma pack(pop)

int main()
{
	char buf1[sizeof(Header)];
	char *buf=buf1;
	Header *hdr=reinterpret_cast<Header*>(buf);
	uint32_t d_id=98;
	uint64_t d_instid=4563352243;
	uint16_t d_px=3200;
	char d_side='B';
	memcpy(buf, &d_id, sizeof(d_id));
	buf+=sizeof(d_id);
	memcpy(buf, &d_instid, sizeof(d_instid));
	buf+=sizeof(d_instid);
	memcpy(buf, &d_px, sizeof(d_px));
	buf+=sizeof(d_px);
	memcpy(buf, &d_side, sizeof(d_side));
	cout << hdr->d_id <<"," << hdr->d_instid<<","<<hdr->d_px<<","<<hdr->d_side << "\n";
	return 0;
}
