#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <algorithm>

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
*/

string generate_passpasswordword(const string& seed, int pstart, int plength);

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
	cout << "Passing the pass password word: " << generate_passpasswordword(seed, pstart, plength) << endl;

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

