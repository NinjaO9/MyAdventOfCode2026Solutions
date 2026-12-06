#pragma once
// little info container for button data ( Then we don't have to re-parse the strings)
class ButtonNode
{
public:
	using Action = int (*) (int, int, int);
	ButtonNode(Action action, int A = 0, int B = 0)
	{
		this->action = action;
		this->A = A;
		this->B = B;
	}

	int Execute(int num) const
	{
		return this->action(num, A, B);
	}

private:
	int A, B;
	Action action;
};

int append(int num, int a, int dummy);
int multiply(int num, int by, int dummy);
int divide(int num, int by, int dummy);
int replace_nums(int num, int find, int replacement);
int get_octal(int num, int dummy, int dummy2);
int backspace(int num, int dummy, int dummy2);

vector<ButtonNode> get_buttons(string input);
ButtonNode make_button(string line);

void find_all_numbers(unordered_set<int>& found_numbers, vector<ButtonNode>& adj_matrix, int cur_num, int prev_num, int depth);