#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <unordered_map>
#include <unordered_set>
#include <set>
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
* Note: I was just being dumb. I had to "optimize" my BFS (implement it correctly).
*/
void update_graph(unordered_map<int, unordered_set<int>>& adj_matrix, string line);

int get_center(int**& distance_map, int size);

void find_all_shortest_paths(unordered_map<int, unordered_set<int>>& adj_matrix, int**& distance_map);

void breadth_first_search(unordered_map<int, unordered_set<int>>& adj_matrix, int**& distance_map, int start);

set<pair<int, int>> find_point(int**& distance_map);

#define POINT_TO_FIND 2026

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
	
	cout << "Center: " << get_center(distanceMap, size) << endl;

	/*
	* Ok, so now that that is working, I need to basically reconstruct the graph. 
	* I am given:
	* The light with ID 1 goes at coordinates 47,30.
	* The light with ID 2 goes at coordinates 29,59.
	* The light with ID 3 goes at coordinates 56,35.
	* 
	* So I have 3 fixed positions. I need to find coords of ID 2026
	* 
	* One cheeky idea:
	* 
	* I already have a distance map, so I can get the distance from ID 1, 2, 3 -> ID 2026. Then, maybe do some reversals there.
	* I may need the distances from ID 1 -> 2, 3 too...
	* Theoretically, the difference in IDs give me a distance already. It should match up to the distance in the map.
	* So the above is true, so then there has to be some way I can connect the distances and position of the points I have to find another position
	* 
	* Oh my god it exists: https://en.wikipedia.org/wiki/True-range_multilateration
	* 
	*/

	set<pair<int, int>> pointPoses = find_point(distanceMap);
	/*
	* Ok, so if this is right, then I get multiple candidates I need to try inputting.
	* Unfortunately, I get multiple candidates, so I need to try each one...
	* And there is a cooldown on the site.......
	* So if none of these are right imma kms..........
	* 
	* Oh thank god, the third answer was the right one
	*/
	for (const auto& p : pointPoses)
	{
		cout << "Candidate position of ID " << POINT_TO_FIND << " <" << p.first << "," << p.second << ">" << endl;
	}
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

set<pair<int, int>> find_point(int**& distance_map)
{
	set<pair<int, int>> candidates;
	//                                1         2         3
	pair<int, int> coords[3] = { { 47, 30 }, {29, 59}, {56, 35} }; // CHANGE THIS IF NEEDED FOR YOUR SOLUTION. This is just the positions I was given, so it will work for me.
	
	/*
	* Trilateration requires Euclidian distances, as opposed to manhattan distances.
	* Though, there is something called Manhattan Trilateration, apparently
	* https://en.wikipedia.org/wiki/Taxicab_geometry
	* Funny enough, looking up Manhattan Trilateration brought up an AOC thread, so I think I'm on the right track
	* https://cp-algorithms.com/geometry/manhattan-distance.html
	* What rabbit hole am I going down bro
	* https://en.wikipedia.org/wiki/Chebyshev_distance
	*/

	for (auto& p : coords)
	{
		int u = p.first + p.second;
		int v = p.first - p.second;
		p.first = u;
		p.second = v;
	}

	// I'm sorry
	int umin = max(max(coords[0].first - distance_map[1][POINT_TO_FIND], coords[1].first - distance_map[2][POINT_TO_FIND]), coords[2].first - distance_map[3][POINT_TO_FIND]);
	int umax = min(min(coords[0].first + distance_map[1][POINT_TO_FIND], coords[1].first + distance_map[2][POINT_TO_FIND]), coords[2].first + distance_map[3][POINT_TO_FIND]);
	int vmin = max(max(coords[0].second - distance_map[1][POINT_TO_FIND], coords[1].second - distance_map[2][POINT_TO_FIND]), coords[2].second - distance_map[3][POINT_TO_FIND]);
	int vmax = min(min(coords[0].second + distance_map[1][POINT_TO_FIND], coords[1].second + distance_map[2][POINT_TO_FIND]), coords[2].second + distance_map[3][POINT_TO_FIND]);

	for (int i = umin; i <= umax; i++)
	{
		for (int j = vmin; j <= vmax; j++)
		{
			bool foundDistance = true;
			for (int k = 0; k < 3; k++)
			{
				if (max(abs(i - coords[k].first), abs(j - coords[k].second)) != distance_map[k + 1][POINT_TO_FIND])
				{
					foundDistance = false;
					break;
				}
			}
			if (foundDistance)
			{
				int x = (i + j) / 2;
				int y = (i - j) / 2;
				candidates.insert( { x, y });
			}
		}
	}

	return candidates;
}