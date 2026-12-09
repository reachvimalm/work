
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

struct OrderParser
{
	OrderParser(string_view filename);
	void run(string_view filename);
};

OrderParser::OrderParser(string_view filename)
{
	ifstream fs(string(filename.begin()));
	string line;
	while(getline(fs, line))
	{
		auto tokens = line|views::split(',');
		for(auto token:tokens)
		{
			ispanstream str1(token);
			string data;
			str1 >> data;
			cout << "Got " << data<<"\n";

		}
		cout << "Line [" << line << "]\n";
	}
}

void run(string_view filename);

int main()
{
	OrderParser op("orderfile.txt");
}
