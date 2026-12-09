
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

struct Order
{
	uint64_t d_id=0;
	uint64_t d_instid=0;
	uint64_t d_qty=0;
	uint64_t d_px=0;
	bool is_bid=false;
	Order *d_next=nullptr;
	Order *d_prev=nullptr;
	Order(uint64_t &p1, uint64_t &p2, uint64_t &p3, uint64_t &p4, bool&p5):
	d_id(p1),d_instid(p2),d_qty(p3), d_px(p4), is_bid(p5)
	{
		cout <<"ctor1 called\n";
	}
	Order(uint64_t &&p1, uint64_t &&p2, uint64_t &&p3, uint64_t &&p4, bool&&p5):
	d_id(p1),d_instid(p2),d_qty(p3), d_px(p4), is_bid(p5)
	{
		cout <<"move param ctor called\n";
	}
};

struct PxLevel
{
	uint64_t d_qty=0;
	uint64_t d_px=0;
	Order *d_head=nullptr;
	Order *d_tail=nullptr;
};

size_t constexpr rangeLevels(uint64_t lowPx, uint64_t highPx, uint64_t tickSize)
{
	return ((highPx-lowPx)/tickSize)+1;
}

struct OrderBook
{
	uint64_t d_range;
	uint64_t d_lowrange=0;
	uint64_t d_highrange=0;
	uint64_t d_tickSize=10;
	vector<PxLevel> d_bid;
	vector<PxLevel> d_ask;
	unordered_map<uint64_t, Order*> d_idMap;
	OrderBook(uint64_t lowPx, uint64_t highPx, uint64_t tickSize):d_range(rangeLevels(lowPx, highPx, tickSize)), d_lowrange(lowPx), d_highrange(highPx),d_tickSize(tickSize),d_bid(d_range), d_ask(d_range)
	{
		
	}
	size_t getIndex(uint64_t px, bool is_bid)
	{
		if(px > d_highrange || px < d_lowrange)
		{
			d_lowrange = px < d_lowrange?px:d_lowrange;
			d_highrange = px > d_highrange?px:d_highrange;
			d_range = rangeLevels(d_lowrange,d_highrange, d_tickSize);
			if(is_bid)
			{ 
			   d_bid.resize(d_range);
			}
			else
			{
			   d_ask.resize(d_range);
			}
		}
		return (is_bid)?((px-d_lowrange)/d_tickSize):((d_highrange - px)/d_tickSize);
	}

	void addOrder(uint64_t id, uint64_t instid, uint64_t qty, uint64_t px, bool is_bid)
	{
		PxLevel *level=nullptr;
		if(is_bid)
		{
			level=&d_bid[getIndex(px,is_bid)];
		}
		else
		{
			level=&d_ask[getIndex(px,is_bid)];
		}
	        addtoPxLevel(*level, id, instid,qty,px,is_bid);
	}

	template<typename... ARGS>
	void addtoPxLevel(PxLevel &level, ARGS&&... args)
	{
		Order *ord= new Order(forward<ARGS>(args)...);
		//Order *ord= new Order(move(args)...);
		//order obj
		ord->d_next=level.d_tail;
		if(level.d_tail)
		{
			level.d_tail->d_prev = ord;
		}
		//px obj
		level.d_tail = ord;

		level.d_qty+=ord->d_qty;
		level.d_px = ord->d_px;
		d_idMap.insert({ord->d_id, ord});
	}

	void print()
	{
		cout << "Bids --> \n";
		for (auto &level:d_bid)
		{
			if(level.d_qty ==0)
				continue;
			auto *ord1 = level.d_tail;
			while(ord1)
			{
				cout << ord1->d_id << "," << ord1->d_instid << "," << ord1->d_qty << "," << ord1->d_px << "," << ord1->is_bid << "\n";
				ord1 = ord1->d_next;
			}
		}
		cout << "Asks --> \n";
		 for(auto &level: d_ask|views::reverse)
		{
			if(level.d_qty ==0)
				continue;
			auto *ord1 = level.d_tail;
			while(ord1)
			{
				cout << ord1->d_id << "," << ord1->d_instid << "," << ord1->d_qty << "," << ord1->d_px << "," << ord1->is_bid << "\n";
				ord1 = ord1->d_next;
			}
		}

	}
};

int main()
{
	OrderBook ob(200,500,10);
	ob.addOrder(1,567,4500,320,true);
	ob.addOrder(2,567,4700,340,true);
	ob.addOrder(3,567,4700,310,true);
	ob.addOrder(100,567,1200,500,false);
	ob.addOrder(101,567,1300,490,false);
	ob.addOrder(102,567,89000,450,false);
	ob.addOrder(103,567,2100,480,false);
	ob.addOrder(100,567,1200,470,false);
	ob.print();
	return 0;

}
