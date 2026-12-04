#include <iostream>
#include <fstream>
#include <string>
#include <sstream>

using namespace std; // I'm going to stop with the "proper" using statements

#define FOREST_SIZE 141 // 141 is my default

int find_trees(const int forest[FOREST_SIZE][FOREST_SIZE], int home_x, int home_y);

int main(void)
{
	/*
	So I just read the question.

	What the fuck.
	*/

	/*
	Notes:
		- Forest seems to be a 142 x 142 square.
		- We could store a 142x142 matrix for easy access and iteration?
	*/

	ifstream infile("input.txt");
	string line;
	int forest[FOREST_SIZE][FOREST_SIZE] = { { 0 }, 0 },
		rowIndex = 0, 
		columnIndex = 0;

	if (!infile.is_open())
	{
		cout << "Uh oh" << endl;
		return 0;
	}

	//stringstream demoForest("#...#\n.....\n.....\n.....\n#...#"); // Remove later

	while (getline(infile, line))
	{
		columnIndex = 0;
		for (auto& c : line)
		{
			if (c == '#')
			{
				forest[rowIndex][columnIndex] = 1;
			}
			columnIndex++;
		}
		rowIndex++;
	}


	for (int i = 0; i < FOREST_SIZE; i++)
	{
		for (int j = 0; j < FOREST_SIZE; j++)
		{
			cout << forest[i][j];
		}
		cout << endl;
	}

	/*
	Algorithm idea:

		- for each tree (TL) we come across, find the next tree to the right (TR) Save distance
		- Check for a tree below TL with same distance. If tree is found, check for a tree with same distance below TR. If both trees exist, square
		- Repeat until all trees on row are exhausted.
	*/

	int squareCount = 0;

	for (int i = 0; i < FOREST_SIZE; i++)
	{
		for (int j = 0; j < FOREST_SIZE; j++)
		{
			if (forest[i][j] != 1) continue;
			squareCount += find_trees(forest, i, j);
		}
	}

	cout << "Squares found: " << squareCount << endl;

}

int find_trees(const int forest[FOREST_SIZE][FOREST_SIZE], int home_x, int home_y)
{
	int distance = 0, treeCount = 0;

	for (int i = home_x + 1; i < FOREST_SIZE; i++)
	{
		if (forest[i][home_y] == 1)
		{
			distance = i - home_x; // No need to check here cause home_x < i < FOREST_SIZE, so 0 < i - home_x < FOREST_SIZE
			if (distance + home_y >= FOREST_SIZE) return treeCount; // At this point making another square is impossible. Distance can only grow.

			if (forest[home_x][home_y + distance] && forest[i][home_y + distance]) treeCount++;
		}
	}
	return treeCount;
}