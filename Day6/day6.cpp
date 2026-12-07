#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <unordered_map>
#include <unordered_set>
#include <queue>
using namespace std;

/*
* So, we want to get the vertex that is supposed to be in the middle of the graph.
* In theory, shouldnt the vertex with the most edges be in the middle?
* If so, we can simply have a frequency map of how many lines (connections) the number shows up on.
* We are told the graph is undirected, so we don't need to worry about any in-degree or out-degree shenanigans.
* 
* Update: The alg works for the example we were given, but not for the input I was given...
*		Its possible that there is duplication going on, so I will use an unordered_set to prevent that and simply find the size of the unordered set.
* 
* Update 2: Ok that still doesn't work, so I have no clue what else I should do. My other thought is taking some time to research
*		graph isomorphism algorithms. "Bundled christmas lights" and "unraveling them" has to have something to do with isomorphism, surely.
* 
* Update 3: So no I was totally off: https://en.wikipedia.org/wiki/Graph_center
* 
* So I realized I have a kind of adj matrix, so I am basically reconstructing the graph.
*	But then.. what..
* 
* So we will use BFS to create a distance matrix. (The wiki page mentions Floyd-Warshall, but an important distinction is that this graph,
*														how I am implementing it, is evenly, positive, weighted. This also means I don't
*														need Djikstra's and can just do a simple BFS to solve it.)
* 
* So it does work. But it takes way too long...
*/
void update_graph(unordered_map<int, unordered_set<int>>& adj_matrix, string line);

int get_center(int**& distance_map, int size);

void find_all_shortest_paths(unordered_map<int, unordered_set<int>>& adj_matrix, int**& distance_map);

void breadth_first_search(unordered_map<int, unordered_set<int>>& adj_matrix, int**& distance_map, int start);

int main(void)
{
	ifstream infile("input.txt");
	if (!infile.is_open())
	{
		cout << "uh oh" << endl;
		return 0;
	}
	string line;

	unordered_map<int, unordered_set<int>> adjMatrix;

	while (getline(infile, line))
	{
		update_graph(adjMatrix, line);
	}
	int size = 0;
	for (const auto& pair : adjMatrix)
	{
		size = max(size, pair.first);
	}
	size++;

	// Creating dynamic matrix
	int** distanceMap = new int*[size];
	for (int i = 0; i < size; i++)
	{
		distanceMap[i] = new int[size];
		for (int j = 0; j < size; j++)
		{
			distanceMap[i][j] = size;
		}
	}

	find_all_shortest_paths(adjMatrix, distanceMap);

	//for (int i = 1; i < size; i++)
	//{
	//	for (int j = 1; j < size; j++)
	//	{
	//		if (distanceMap[i][j] == INT32_MAX - 1)
	//		{
	//			cout << "i ";
	//			continue;
	//		}
	//		cout << distanceMap[i][j] << " ";
	//	}

	//	cout << endl;
	//}
	
	cout << "Center: " << get_center(distanceMap, size) << endl;
}

// Vertex with minimal eccentricity: https://en.wikipedia.org/wiki/Distance_(graph_theory)#Related_concepts
int get_center(int**& distance_map, int size)
{
	int min_eccentricity = size;
	int candidate = 0;
	for (int i = 1; i < size; i++)
	{
		int eccentricity = 0;
		for (int j = 1; j < size; j++)
		{
			if (distance_map[i][j] == size) continue; // ignore invalid spots
			eccentricity = max(eccentricity, distance_map[i][j]);
		}
		if (eccentricity == 0) continue; // Something weird happened... (I should check this later)
		if (min_eccentricity > eccentricity)
		{
			//cout << "Candidate changed: " << candidate << "," << min_eccentricity <<  " -> " << i << "," << eccentricity << endl;
			min_eccentricity = eccentricity;
			candidate = i;
		}
	}
	return candidate;
}

// We know the expected format is A-B,C,...
// So we can delim on - first, then continue for commas.
void update_graph(unordered_map<int, unordered_set<int>>& adj_matrix, string line)
{
	stringstream ss(line);
	string token;

	getline(ss, token, '-');
	int key = stoi(token);

	while (getline(ss, token, ','))
	{
		int val = stoi(token);
		adj_matrix[key].insert(val);
		adj_matrix[val].insert(key);
	}
}

// Idea: BFS across all verticies in the graph, updating the distancemap
void find_all_shortest_paths(unordered_map<int, unordered_set<int>>& adj_matrix, int**& distance_map)
{
	for (const auto& p : adj_matrix)
	{
		breadth_first_search(adj_matrix, distance_map, p.first);
	}
}

void breadth_first_search(unordered_map<int, unordered_set<int>>& adj_matrix, int**& distance_map, int start)
{
	// <node, distance>
	queue<pair<int, int>> q;

	q.push({ start, 0 });
	distance_map[start][start] = 0;

	while (!q.empty())
	{
		auto p = q.front();
		q.pop();
		for (auto neighbor : adj_matrix[p.first])
		{
			if (distance_map[start][neighbor] <= p.second + 1) continue; // Shorter path already found, forget it
			distance_map[start][neighbor] = p.second + 1;

			q.push({ neighbor, p.second + 1 });
		}
	}
}