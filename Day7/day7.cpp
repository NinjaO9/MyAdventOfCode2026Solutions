#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <map>

using namespace std;

/*
* So we are parsing instructions.
*	Then, clearly, we would need something to have up keep track on what means what.
*	We can have an hash map, where each key connects to a pair of dynamically updating coordinates (or maybe coordinate equations?)
*	We can also recurse through the instruction set, this way we initialize all the values and update as we traverse the instruction set.
* 
* After looking at the instruction set more, I'm actually not sure if that is the play...
* 
* 
* At the very least, I need to parse each instruction to keep track of "is at", "is between" etc etc
* 
* Or maybe, I map the instructions, and then start at shovel, recurse down until I find an area that we definately know, and then find the position from there.
* 
* Update: FIRST TRY BABYYYY
* 
* So to find X we can do the same thing we already did.
* 
* Now, as a precaution I will add an optimization, where we will update the knownPositions as we go.
* Though, I fear that maybe I will hit a stack overflow anyways :(
* 
* And abort() was called, strangely
* 
* So the issue is that there are some keys that are never actually defined as a key, so we need to make the equation on our own.
* Fucckkkkk
* 
* So after more looking into it, it seems like some points are the same
* So if I run into a dead end, I need to look into the positions that the same 'renamed' varaibles are at.
* 
* Clearly, this is a systems of equations question. (Thats what I've been doing). I basically just need to make the solver more "advanced".
* Row reduction: https://en.wikipedia.org/wiki/Gaussian_elimination
* 
* UPDATE FOR PART 2:
* 
*	Although it could be interesting to make an algothim to solve the system of equations, I opted to just solve the question manually... using pen & paper math
*	As such, I did not write an algorithm to solve part 2. However, one could assume I would need to construct equations (potentially refactor how I handle the equations map)
*	And dynamically update and modify varaibles until I end up solving for what I want. Something akin to REF or RREF, maybe.
*	Admittedly, that is a lot more mathy than I care to get into though, so... (Also, manually solving for X proved to be very quick)
*/

// Maps a point to the equation (Either "Is At", "Is", or "Is Between"

void populate_equation_map();
pair<int, int> find_shovel();
pair<int, int> resolve_location(string key);

unordered_map<string, string> equationMap;
unordered_map<string, pair<int, int>> knownPositions;

int main(void)
{
	populate_equation_map();
	for (const auto& p : knownPositions)
	{
		cout << p.first << " is at " << "<" << p.second.first << "," << p.second.second << ">" << endl;
	}
	for (const auto& p : equationMap)
	{
		cout << p.first << " " << p.second << endl;
	}

	auto shovelPos = find_shovel();
	cout << "Shovel position: " << shovelPos.first << "," << shovelPos.second << endl;

	auto XPos = resolve_location("X");
	cout << "X position: " << XPos.first << "," << XPos.second << endl;
}

// So here we are doing some string parsing to get our equations and known points.
void populate_equation_map()
{
	ifstream infile("input.txt");
	if (!infile.is_open())
	{
		cout << "Uh oh" << endl;
		return;
	}
	string line;
	while (getline(infile, line))
	{
		istringstream ss(line);
		string key;
		string equation;
		string garbage;
		ss >> key;
		
		if (line.find("is at") != string::npos)
		{
			ss >> garbage;
			ss >> garbage;

			getline(ss, equation, ',');
			int x = stoi(equation);
			getline(ss, equation, ',');
			int y = stoi(equation);
			knownPositions[key] = { x, y };
		}
		else if (line.find("is between") != string::npos)
		{
			ss >> garbage;
			ss >> garbage;
			getline(ss, equation);
			equationMap[key] = equation;
		}
		else
		{
			ss >> garbage;
			getline(ss, equation);
			equationMap[key] = equation;
		}
	}
}

pair<int, int> find_shovel()
{
	return resolve_location("SHOVEL");
}

// Rec func to resolve the position of a key
pair<int, int> resolve_location(string key)
{
	if (knownPositions.contains(key))
	{
		return knownPositions[key];
	}

	string eq = equationMap[key];
	stringstream ss(eq);

	if (eq.find("and") != string::npos) // X and Y (between)
	{
		string k1, k2, garbage;
		ss >> k1;
		ss >> garbage;
		ss >> k2;
		auto pos1 = resolve_location(k1);
		knownPositions[k1] = pos1;
		auto pos2 = resolve_location(k2);
		knownPositions[k2] = pos2;
		return { (pos1.first + pos2.first) / 2, (pos1.second + pos2.second) / 2 };
	}
	else // The only other possibility is "from", cause "is at" is already handled by being in the knownPositions
	{
		stringstream tss(eq);
		string p, garbage, key;
		getline(ss, p, ',');
		int x = stoi(p);
		getline(ss, p, ',');
		int y = stoi(p);
		tss >> garbage;
		tss >> garbage;
		tss >> key;
		auto refPos = resolve_location(key);
		knownPositions[key] = refPos;
		return { x + refPos.first, y + refPos.second };
	}
}
