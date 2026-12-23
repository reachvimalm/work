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
/*
struct Meta1
{
	template <uint64_t VAL> 
	uint64_t calcFactorial()
	{
		if(VAL == 0)
		{
			return 1;
		}
		return VAL*calcFactorial<VAL-1>();
	}
};*/

	template <uint64_t VAL> 
	constexpr uint64_t calcFactorial1()
	{
		if constexpr (VAL == 0)
		{
			return 1;
		}
		else
		{
			return VAL*calcFactorial1<VAL-1>();
		}
	}
int main()
{
	cout << " fact [" << calcFactorial1<5>() << "]\n";

return 0;
}
