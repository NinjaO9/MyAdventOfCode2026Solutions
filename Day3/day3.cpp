#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include <map>
#include <algorithm>

using namespace std; // I'm going to stop with the "proper" using statements

#define FOREST_SIZE 141 // 141 is my default

int find_trees(const int forest[FOREST_SIZE][FOREST_SIZE], int home_x, int home_y);
int find_trees_diagonal(const vector<vector<pair<int, int>>>& tree_store);
void fill_tree_distance_map(const vector<vector<pair<int, int>>>& tree_store, map<double, vector<pair<int, int>>>& distance_map, const pair<int, int>& home_tree);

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

	vector<vector<pair<int, int>>> treeStore;

	if (!infile.is_open())
	{
		cout << "Uh oh" << endl;
		return 0;
	}

	stringstream demoForest("....#..\n.......\n#......\n.......\n......#\n.......\n..#...."); // Remove later

	while (getline(demoForest, line))
	{
		columnIndex = 0;
		vector<pair<int, int>> row;
		treeStore.push_back(row);
		for (auto& c : line)
		{
			if (c == '#')
			{
				forest[rowIndex][columnIndex] = 1;
				pair<int, int> treePos(rowIndex, columnIndex);
				treeStore[rowIndex].push_back(treePos);
			}
			columnIndex++;
		}
		rowIndex++;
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


	/*
	Part 2 is no better bro

	New Idea: 
		- We can transcribe a tree as a pair of coordinates (x, y).
		- We save a list of trees for each row of the forest. (Vector of Vectors containing Pairs)
		- For each tree in a row:
			- Follow the original algorithm
			- Expand to also consider trees on other rows. How that works:
				- If a tree on a different row is on the same column as the tree we are investigating, skip it. (We have already seen this square, if it exists)* see a
				- When looking at trees on other rows, we need to consider the true distance (use pythagorean theorem)
														 // Ignore - We can store a map of true distances from our start tree? Then if the distance = 4 then we found a square?
				- Cooked idea: What if we store a mapping of the distances of trees from our starter tree. If the distance count is atleast 4, we need to compare the trees 
								that have the same distance against each other and make sure they exist in each other's distance check.

	*/

	squareCount += find_trees_diagonal(treeStore);

	cout << "Squares found (including diagonal): " << squareCount;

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

int find_trees_diagonal(const vector<vector<pair<int, int>>>& tree_store)
{

	map<pair<int, int>, map<double, vector<pair<int, int>>>> globalDistanceMap;

	int squareCount = 0;
	
	// Filling in distance map
	for (const auto& row : tree_store)
	{
		for (const auto& treePos : row)
		{
			fill_tree_distance_map(tree_store, globalDistanceMap[treePos], treePos);
		}
	}

	// Holy nesting bro
	for (const auto& distanceMap : globalDistanceMap)
	{
		for (const auto& distance : distanceMap.second)
		{
			for (const auto& tree : distance.second)
			{
				int equalSides = 0;
				for (const auto& potentialTree : distance.second)
				{
					if (tree == potentialTree) continue;
					auto contenderDistanceMap = globalDistanceMap[tree][distance.first];
					if (find(contenderDistanceMap.begin(), contenderDistanceMap.end(), potentialTree) != contenderDistanceMap.end())
					{
						if (++equalSides == 4)
						{
							squareCount++;
							break;
						}
					}
				}
			}
		}
	}

	return squareCount;
}

void fill_tree_distance_map(const vector<vector<pair<int, int>>>& tree_store, map<double, vector<pair<int, int>>>& distance_map, const pair<int, int>& home_tree)
{
	// Filling in distance map
	for (const auto& row : tree_store)
	{
		for (const auto& treePos : row)
		{
			if (treePos.first <= home_tree.first) break; // We are only going to be interested in squares BELOW the home_tree (previous calls should take care of squares above)
			int dx = abs(home_tree.first - treePos.first);
			int dy = abs(home_tree.second - treePos.second);
			int distance = sqrt(pow(dx, 2) + pow(dy, 2));

			distance_map[distance].push_back(treePos);
		}
	}
}

/*
* a. We know this because trees on the same column will form a straight line. A square has 4 90 degree angles, with even length sides. 
*			Thus, the remaining sides MUST also be respecting a striaght line (line that flows with the grid).
*   
* 
*/