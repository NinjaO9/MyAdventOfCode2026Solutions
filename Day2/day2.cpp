#include <iostream>
#include <fstream>
#include <string>

using std::cout, std::endl;

using std::ifstream;
using std::string;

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
	int stateIndex = 0;

	for (auto& c : program)
	{
		distance++;
		stateIndex = (stateIndex + 1) % 6;
		while (c != state[stateIndex])
		{
			stateIndex = (stateIndex + 1) % 6;
			distance++;
		}
	}

	cout << "Distance traveled: " << distance << endl;


}