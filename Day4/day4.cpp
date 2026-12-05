#include <iostream>
#include <fstream>
#include <string>

using namespace std;
/*
* longest repeating substring?
* 
* So we want to find the smallest substring that can be repeated in a string.
* Then, we return the length of that substring.
* 
* Adding extra challenge, we can insert any color at certain spaces that contain a ?
*/

/*
* Initial idea: Freq map, goal is to make the freq map as even as possible.
*		The example with ovyvo kinda throws a wrench in it though... There looks to be some strategy to this rather than a brute force.
*		The vrv example also throws a wrench... we would need to choose between r or v, and which is more optimal..
*/

/*
* I mean, I guess we could just begin recording a substring and then analyze the substring when we see a repeated value?
* 
* I just realized this could be a typical sliding window problem.
* 
* sliding window does not seem to be working for the parts with '?'  (Unless I'm dumb)	
* 
* Another idea is to maybe brute force check for minimum length?
* 
* given rgbrgbrgbrgb
* 
* look for L = 1 (Checking if each letter is the same. If not, fail)
* look for L = 2; each value on index = i + L must be the same (or must contain 1 letter + n ? or all ?)
* look for L = 3; index = i + L must be the same or ....
* 
* So maybe we run that?
* 
* 
* 
* 
* 
*/

#define LONG_ASS_BARCODE_MODE true

int minimum_repeating_substr(string instruction);

int main(void)
{
	ifstream infile("input.txt");
	if (!infile.is_open())
	{
		cout << "Uh oh" << endl;
		return 0;
	}
	int reqInstrCount = 0;
	string lineBuffer;

#if LONG_ASS_BARCODE_MODE // Not much to say here

	string barcodeLine;
	while (getline(infile, lineBuffer))
	{
		barcodeLine.append(lineBuffer);
	}

	reqInstrCount = minimum_repeating_substr(barcodeLine);

#else

	while (getline(infile, lineBuffer))
	{
		reqInstrCount += minimum_repeating_substr(lineBuffer);
	}

#endif
	cout << "Total number of required instructions: " << reqInstrCount << endl;
}

/*
* Ok so better explanation of whats going on here (better than above)
* 
* Given an input, s, we want to start from the smallest potential length and work our way up.
* Clearly, we start at 1 to let this happen (length is the size of the smallest instruction repeat.)
* 
* Now, for each experiment we want to do on a given length, we want to make sure that the character at instr[i] == instr[length]
* 
* Why?
* 
* If we assume that our guess for length is correct, then that means for any character, c, met at an index i, it should repeat every [length] index.
* 
* Example:
* 
* rgdrgdrgdrgd
* 
* At length = 1. (start = 0) Set instr[start] (r) to our key because each repeating character should be the same. Let i be set to the value of start.
*					Notice instr[i + length] != r (it is g). So, the smallest repeating cannot be 1.
* 
* At length = 2 (start = 0) Set instr[start] (r) to our key. Notice again, instr[i + length] != r (it is d). So, smalled repeating cannot be 2.
* 
* At length = 3 (start = 0) Set instr[start] (r) to our key. This time, instr[i + length] == r, so we are safe for now. i += length; continue until i > size. Notice that the pattern does, infact, repeat. So r passes teh checks.
*				(start = 1) instr[start] (g) to our key. instr[i + length] respects, and so does future i + length checks. g passes
*				(start = 2) instr[start] (d) to our key. same as above. No issues were found, so we found the minimal, 3.
* 
* This one took some thinking, but it clicked eventually. I think I'm more proud of Day 3 tbh
* 
*/
int minimum_repeating_substr(string instruction)
{
	int instructionSize = instruction.size();

	// Theres gotta be a way to optimize this istg. I have an inkling 2ptr could help but that would require more brain power.
	for (int length = 1; length <= instructionSize; length++)
	{
		bool issueFound = false;
		for (int start = 0; start < length; start++) // This loop is meant to help us set the key
		{
			char key = instruction[start];
			for (int i = start + length; i < instructionSize; i += length) // Each iteration of THIS loop has some key in mind 
			{
				if (key == '?' && instruction[i] != key)
				{
					key = instruction[i]; // Assume that the question there inherits item at instruction i. This will be our new forced value.
				}
				else if (key != instruction[i] && instruction[i] != '?')
				{
					issueFound = true;
					break;
				}
			}
			if (issueFound) break;
		}
		if (!issueFound) return length;
	}
	return 0; // Shouldn't happen I think (Unless instruction has no substr)
}


// Original Idea here:

//int minimum_repeating_substr(string instruction)
//{
//	// Base cases
//	if (instruction.size() == 1) return 1;
//	if (instruction.size() == 2) return instruction[0] == instruction[1] ? 1 : 2;
//
//	int p1 = 0, p2 = 1, strSize = instruction.size();
//	int minSize = INT32_MAX;
//
//	while (p2 != strSize)
//	{
//		if (instruction[p1] == instruction[p2])
//		{
//			minSize = min(p2 - p1, minSize);
//			p1++;
//		}
//		p2++;
//	}
//	return minSize;
//}