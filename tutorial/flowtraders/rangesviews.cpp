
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

int main()
{
	vector<int> myvec={324,24332,31,11,1,11221,5};
	auto newview = myvec|views::transform([](auto &ref){return ref*400;});
	for (const auto &val:newview)
	{
		cout << "Data " << val <<"\n";
	}
	return 0;
}
