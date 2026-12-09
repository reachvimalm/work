#include <iostream>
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
#include <thread>

using namespace std;

template <class T>
class SPSC
{	
	const size_t d_capacity;
	vector<T> d_buff;
	alignas(64) atomic<size_t> d_head;
	alignas(64) atomic<size_t> d_tail;
public:
	SPSC(size_t capacity):d_capacity(capacity+1), d_buff(d_capacity),d_head(0),d_tail(0)
	{
	}

	template <class U>
	bool push(U &&val)
	{
		size_t head=d_head.load(memory_order_relaxed);
		if((head+1)%d_capacity == d_tail.load(memory_order_acquire))
		{
			return false;
		}
		d_buff[head]=forward<U>(val);
		d_head.store((head+1)%d_capacity, memory_order_release);
		return true;
	}

	std::optional<T> pop()
	{
		size_t tail=d_tail.load(memory_order_relaxed);
		if(tail == d_head.load(memory_order_acquire))
		{
			return nullopt;
		}
		T val=move(d_buff[tail]);
		d_tail.store((tail+1)%d_capacity, memory_order_release);
		return val;
	}
};

int main()
{
	const size_t maxNum=1000000;
	SPSC<uint64_t> myqueue(maxNum);
	{
	jthread thread([&myqueue]()
	{
		uint64_t count=maxNum;
		while(count-- !=0)
		{
			assert(myqueue.push(count) == true);
		}

	});
	jthread thread2([&myqueue]()
	{
		uint64_t count=maxNum;
		while(count-- !=0)
		{
			auto val = myqueue.pop();
			cout << val.value() << "\n";
		}

	});
	}
	return 0;
}
