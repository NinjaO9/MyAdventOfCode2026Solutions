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

#define FIND_MIN true

int main(void)
{
	/*
		Note for self:

		Pair structure: <id, freq>
	*/

	auto mincompare = [](pair<int, int> l, pair<int, int> r) { return l.second > r.second; }; // Swap between a max vs min heap. (< or > respectively)
	auto maxcompare = [](pair<int, int> l, pair<int, int> r) { return l.second < r.second; }; // Swap between a max vs min heap. (< or > respectively)


	// preparing data structures I will use for this
	auto compare = FIND_MIN ? maxcompare : mincompare;
	unordered_map<int, int> freqmap; // get frequency of the tags
	priority_queue<pair<int, int>, vector<pair<int, int>>, decltype(compare)> pqueue(compare); // get top 3 elements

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

		if (compare(p, pqueue.top())) // p, pqueue.top() for max heap | pqueue.top(), p for min heap
		{
			pqueue.pop();
			pqueue.push(p);
		}
	}

	int product = 1;
	while (!pqueue.empty())
	{
		auto pq = pqueue.top();
		pqueue.pop();
		product *= pq.first;
		cout << "<" << pq.first << "," << pq.second << ">" << endl;
	}

	cout << "Most common product: " << product << endl;
}