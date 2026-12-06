#include "day5.hpp"

/*
* Initial idea: Not too bad, we could maybe represent the buttons as a graph and preform a bounded DFS. 
* 
* More detail:
* 
* We make a complete* graph with all the buttons. (not complete by definition. The graph will have self-loops on each vertex) (see a)
* Then, for each vertex on the graph (r), we can use that vertex as the root of a given bounded DFS.
*		"What do you mean bounded DFS"?, we want at most 3 button presses, so the depth that the graph goes is 3
* For each depth (1, 2, 3) we go for the DFS, if we haven't seen the number before, add it to our collection of numbers. Otherwise, skip it.
* 
* 
* *a: A complete graph is a simple graph where each vertex is contains an edge to each other vertex. Having self-loops contradicts the definition of a simple graph.
*		But I can't think of a name for a complete graph that also contains self-loops, so... its a modified complete graph.
* 
*/

#define BUTTON_COUNT 6

enum Key
{
	BUTTON,
	DEPTH,
	CURNUM,
	PREVNUM,
};

#define PART_1 false // Toggles p1 or p2 (depth vs num size (4))

int main(void)
{
	ifstream infile("input.txt");
	if (!infile.is_open())
	{
		cout << "Uh oh" << endl;
		return 0;
	}

	string line;
	getline(infile, line);
	vector<ButtonNode> buttons = get_buttons(line);

	unordered_set<int> foundNumbers;

	find_all_numbers(foundNumbers, buttons);

	int total = 0;
	for (const auto& i : foundNumbers)
	{
		total += i;
	}
	cout << "All numbers from buttons: " << total << endl;

	/*
	* Part 2 is really just a manner of redoing our base case to check for a number greater than 9999 (4 digits)
	* 
	* Update: I kept getting a stack overflow. So... I had to make DFS iteratively rather than recursive (sad times)
	*/
}

vector<ButtonNode> get_buttons(string input) // Help get each button
{
	istringstream instream(input);
	vector<ButtonNode> buttons;
	string line;
	while (instream >> line)
	{
		line = line.substr(1, line.size() - 2); // remove [ ]
		buttons.push_back(make_button(line));
	}

	return buttons;
}

ButtonNode make_button(string line) // Parses line to determine what action should be executed.
{
	if (line[0] == '/')
	{
		int dnum = stoi(line.substr(1, line.size() - 1));
		return ButtonNode(divide, dnum);
	}
	if (line[0] == '*')
	{
		int dnum = stoi(line.substr(1, line.size() - 1));
		return ButtonNode(multiply, dnum);
	}
	if (size_t pos = line.find("->"); pos != string::npos)
	{
		string sub = line.substr(0, pos);
		int num1 = stoi(sub);
		sub = line.substr(pos + 2, line.size() - pos);
		int num2 = stoi(sub);
		return ButtonNode(replace_nums, num1, num2);
	}
	if (line == "oct")
	{
		return ButtonNode(get_octal);
	}
	if (line == "bksp")
	{
		return ButtonNode(backspace);
	}
	return ButtonNode(append, stoi(line));

}

// Goes and finds all the numbers possible using the neighboring nodes. (DFS)
void find_all_numbers(unordered_set<int>& found_numbers, vector<ButtonNode> button_list)
{
	// debug shi
	//for (int i = 0; i < depth; i++)
	//{
	//	cout << " ";
	//}
	//cout << depth << "| " << cur_num << " " << prev_num << endl;

	stack<tuple<ButtonNode, int, int, int>> dfsStk;

	// Setup stack
	for (const auto& b : button_list)
	{
		int newNum = b.Execute(0);
		dfsStk.push({b, 0, newNum, 0});
	}

	// Iterative DFS
	while (!dfsStk.empty())
	{
		auto tup = dfsStk.top();
		dfsStk.pop();
		int depth = get<DEPTH>(tup);
		int curNum = get<CURNUM>(tup);

#if PART_1
		if (depth == 3 || curNum == get<PREVNUM>(tup)) continue;

#else
		if (curNum > 9999 || curNum == get<PREVNUM>(tup) || found_numbers.contains(curNum)) continue;

#endif

		found_numbers.insert(curNum);

		for (const auto& b : button_list)
		{
			int newNum = b.Execute(curNum);
			dfsStk.push({ b, depth + 1, newNum, curNum });
		}
	}
}

// Generic button actions.

int append(int num, int a, int dummy)
{
	if (a == 0) return num * 10;
	int placements = 0;
	int ta = a;
	while (ta != 0)
	{
		num *= 10;
		ta /= 10;
	}
	return num + a;
}

int multiply(int num, int by, int dummy)
{
	return num * by;
}

int divide(int num, int by, int dummy)
{
	return num / by;
}

int replace_nums(int num, int find, int replacement)
{
	int place = 1;
	int newnum = 0;
	if (num == 0) return replacement;
	while (num != 0)
	{
		int digit = num % 10;
		if (digit == find) digit = replacement;
		newnum += digit * place;
		place *= 10;
		num /= 10;
	}
	return newnum;
}

int get_octal(int num, int dummy, int dummy2)
{
	stringstream buffer;
	buffer << oct << num;
	return stoi(buffer.str());
}

int backspace(int num, int dummy, int dummy2)
{
	return num / 10;
}

// End generic button actions