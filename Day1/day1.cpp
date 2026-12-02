#include <iostream>
#include <fstream>
#include <queue>
#include <string>
#include <unordered_map>
#include <vector>

using std::cin, std::cout, std::endl;

using std::priority_queue;
using std::unordered_map;
using std::vector;
using std::pair;

using std::ifstream;
using std::string;

int main(void)
{
	/*
		Note for self:

		Pair structure: <id, freq>
	*/

	// preparing data structures I will use for this
	auto compare = [](pair<int, int> l, pair<int, int> r) { return l.second > r.second; };
	unordered_map<int, int> freqmap; // get frequency of the tags
	priority_queue<pair<int, int>, vector<pair<int, int>>, decltype(compare)> pqueue; // get top 3 elements

	ifstream infile("input.txt");
	string line; // buffer

	if (!infile.is_open())
	{
		cout << "Uh oh" << endl;
	}

	while (getline(infile, line))
	{
		freqmap[std::stoi(line)]++;
	}

	for (auto p : freqmap)
	{
		if (pqueue.size() != 3)
		{
			pqueue.push(p);
			continue;
		}

		if (compare(p, pqueue.top()))
		{
			pqueue.pop();
			pqueue.push(p);
		}
	}

	int product = 1;
	while (pqueue.size() != 0)
	{
		auto pq = pqueue.top();
		pqueue.pop();
		product *= pq.first;
		cout << "<" << pq.first << "," << pq.second << ">" << endl;
	}

	cout << "Result: " << product << endl;

	
}