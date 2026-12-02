#include <iostream>
#include <fstream>
#include <string>

using std::cout, std::endl;

using std::ifstream;
using std::string;

void insertToMap(char& c, int map[]);

int main(void)
{
	ifstream infile("input.txt");
	if (!infile.is_open())
	{
		cout << "Uh oh" << endl;
		return 0;
	}

	string program;
	long int distance = 0;

	std::getline(infile, program);

	char state[6] = { 'r', 'o', 'y', 'g', 'b', 'v' };
	int freqmap[6] = { 0 };
	int stateIndex = 0;

	// Get to the next valid state for each item in the program.
	for (auto& c : program)
	{
		distance++;
		stateIndex = (stateIndex + 1) % 6;
		insertToMap(c, freqmap);
		while (c != state[stateIndex])
		{
			stateIndex = (stateIndex + 1) % 6;
			distance++;
		}
	}

	cout << "Distance traveled: " << distance << endl;

	int maxdistance = 0;
	int zerocount = 0;

	// Making the robot route on itself makes it move 6 times
	for (int i = 0; i < 6; i++)
	{
		maxdistance += freqmap[i] * 6;
		if (freqmap[i] * 6 == 0) zerocount++;
	}

	// If we go from some state to another, we travel 5. This only happens once per state change so we subtract once.
	// Similarly, going from r -> b will be 4, r -> g will be 3, etc etc.
	// This would fail if the program only consisted of one state.
	// So, we add a zero count. If zero count == 5, then there is only one state.
	for (int i = 0; i < 5 && zerocount != 5; i++)
	{
		maxdistance--;
	}

	cout << "Max Distance traveled: " << maxdistance << endl;

}

void insertToMap(char& c, int map[])
{
	switch (c)
	{
	case 'r':
		map[0]++;
		break;
	case 'o':
		map[1]++;
		break;
	case 'y':
		map[2]++;
		break;
	case 'g':
		map[3]++;
		break;
	case 'b':
		map[4]++;
		break;
	case 'v':
		map[5]++;
		break;
	}
}