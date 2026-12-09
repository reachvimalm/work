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



template<typename T>
concept MyIntegral = is_integral_v<T>;

template<MyIntegral T>
void myfunc(T val)
{
	cout << "Got integral " << val << "\n";
}

int main()
{
	myfunc(10);
	myfunc('C');
	return 0;
}
