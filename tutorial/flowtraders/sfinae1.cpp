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
enable_if_t<is_integral_v<T>, void>
myfunc(T val)
{
	cout << "Got integral " << val << "\n";
}

template<typename T>
enable_if_t<is_floating_point_v<T>, void>
myfunc(T val)
{
	cout << "Got float " << val << "\n";
}

int main()
{
	myfunc(10.0);
	myfunc(10);
	myfunc('C');
	return 0;
}
