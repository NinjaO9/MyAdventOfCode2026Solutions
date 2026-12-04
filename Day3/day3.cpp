#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <cmath>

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

	//ifstream infile("input.txt");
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


	while (getline(infile, line))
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
	/*
	* Note for myself because I keep forgetting:
	* 
	*	unordered_map<tree, unordered_map<distance, trees>>
	*/
	for (const auto& distanceMap : globalDistanceMap)
	{
		for (const auto& distance : distanceMap.second)
		{
			set<pair<int, int>> contenderTrees;

			for (const auto& tree : distance.second)
			{
				double expectedDistance = round(sqrt(pow(distance.first, 2) * 2) * 100) / 100.0; // Pythagorean theorem to get expected distance of opp. point if adj. points are some distance
				auto contenderDistanceMap = globalDistanceMap[tree][distance.first]; // Get the distance map of a tree that is k units away
				for (const auto& potentialTree : contenderDistanceMap) // Find all possible contenders that are expectedDistance from the main tree
				{
					if (potentialTree == distanceMap.first) continue;
					int dx = abs(potentialTree.second - distanceMap.first.second); // potentialTree.x - baseTree.x
					int dy = abs(potentialTree.first - distanceMap.first.first); // potentialTree.y - baseTree.y

					double distance = round(sqrt(pow(dx, 2) + pow(dy, 2)) * 100) / 100.0;

					if (distance == expectedDistance)
					{
						if (contenderTrees.contains(potentialTree))
						{
							squareCount++;
							continue;
						}
						contenderTrees.insert(potentialTree);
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
			if (treePos.second == home_tree.second) continue; // We don't want trees on the same column (see a or above)
			int dy = abs(home_tree.first - treePos.first);
			int dx = abs(home_tree.second - treePos.second);
			double distance = sqrt(pow(dx, 2) + pow(dy, 2));

			distance_map[distance].push_back(treePos);
		}
	}
}

/*
* a. We know this because trees on the same column will form a straight line. A square has 4 90 degree angles, with even length sides. 
*			Thus, the remaining sides MUST also be respecting a striaght line (line that flows with the grid).
*	Now, what if we have a diamond? Recall that we only care about how far trees are from our home tree, so if we have a diamond then the length between the home tree
*		and the opposite tree will be equal to distance <= sqrt(pow(l, 2) * 2)
*   
* 
*/