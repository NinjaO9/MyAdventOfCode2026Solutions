#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <algorithm>
#include <cmath>

using namespace std;

/*
* Alright, this doesn't seem too bad of a puzzle. We start with our seed with a growing sliding window.
* We append the reverse of the substr within the sliding window to the end of the password.
* Once the size of the string is >= start + length, we can grab the substr from start to start + length.
* One concern: String could get too big
* 
* To circumvent this, we can get the size of the original seed. Once the start of the window passes the original seed, 
*	we start cutting off the beginning of the string before the start of the sliding window(?)
* 
* Aaand we hit that shit first try
* 
* Funny enough, part 2 seems to tackle the exact problem I was worried about lol
* 
* After more consideration, I don't think removing the characters from the beginning will be enough. The string grows much faster than the removal of the beginning
* Interestingly, the string seems to grow at a certain rate though (1 -> 2, 2 -> 3, 3 -> 6, 4 -> 10), which is the triangular number
* The triangular number is calculated by x = (n^2 + n)/2. We can get the max number of a group (x) by plugging in a generation.
* N (the group) is also proportional to the size of it (group 1 has a size of 1)
* Also, the size of the string we are generating is equal to len(seed) + triangular(groupCount)
* Overall, we need to predict what the character at a certain position will be. we can solve for what group the index is in by manipulating the triangular number to solve for n.
* Now that we can get the hypotheical index that the character for our password would be, we need to find what character it actually is. To do that, we can work backwards until we get to our initial seed.
* n^2 + n - 2x = 0
* (Quadratic formula stuff on paper)
* n = (sqrt(8(x - len(seed)) + 1) + 1)/2
* We only consider the postive root because we cannot go lower than 0 to index an array
* But now, given some number x, we can find what group it is a part of.
* Now we need to find what the specific index is for this group:
*	taking the same x:
*		y = x - len(seed) - triangular(n)
*		(We substract the length of seed because it currently acts as an offset. We want to see how deep the index is in the group, so ignore the seed offset. We also remove the triangular because having x gives us a number meant to represent a raw index in group n.
* We also need to see where the value was copied from:
*	z = 2n - 2 - y
* 
* Note that the index that the window/group starts is at (n - 1)
* the length of the group is n, and so the final index of the group is:
* (n - 1) + n - 1
* In other words:
* 2n - 2
* 
* Then we subtract y to have our offset from the start be applied.
* "But I thought k was offset from the start of the window?"
* True, but note that the group that *this* group copies from is actually the reverse. So, y is not the offset from the start.
* 
* And it works!
* 
*/

string generate_passpasswordword(const string& seed, int pstart, int plength);

string predict_passpasswordword(const string& seed, long long pstart, int plength);


int main(void)
{
	ifstream infile("input.txt");

	if (!infile.is_open())
	{
		cout << "uh oh" << endl;
		return -1;
	}

	string line, garbage, seed;
	int pstart, plength;

	// I gotta clean ts up istg
	getline(infile, line);
	istringstream ss(line);
	ss >> garbage;
	ss >> seed;

	getline(infile, line);
	istringstream ss2(line);
	ss2 >> garbage;
	ss2 >> garbage;
	ss2 >> pstart;

	getline(infile, line);
	istringstream ss3(line);
	ss3 >> garbage;
	ss3 >> garbage;
	ss3 >> plength;

	cout << "Seed: " << seed << " Start: " << pstart << " Length: " << plength << endl;
	cout << "Passing the pass password word: " << predict_passpasswordword(seed, pstart + 100000000000000, plength) << endl;

}

string generate_passpasswordword(const string& seed, int pstart, int plength)
{
	string password, aux;
	int wstart = 0, wlength = 1;

	aux = seed;

	while (aux.size() < (pstart + plength)) // Just gonna construct the word that contains the password. Then get the substring
	{
		string wsubstr = aux.substr(wstart++, wlength++);
		reverse(wsubstr.begin(), wsubstr.end());
		aux += wsubstr;
	}

	string passpasswordword = aux.substr(pstart - 1, plength);
	return passpasswordword;
}

string predict_passpasswordword(const string& seed, long long pstart, int plength)
{
	string password(plength, ' ');

	long long group = 0, offset = 0, pred = 0;
	int seedLength = seed.length();
	long long index = 0;

	for (int i = 0; i < plength; i++)
	{
		index = pstart + i - 1;
		while (index >= seedLength)
		{
			group = ((int)sqrt(8 * (index - seedLength) + 1) + 1) / 2;
			offset = index - seedLength - group * (group - 1) / 2;
			pred = 2 * group - 2 - offset;
			index = pred;
		}
		password[i] = seed[index];
	}
	return password;
}