#include<iostream>
#include<tuple>
#include<vector>
#include<math.h>
#include<map>


using namespace std;

class Polynomial{
	private:
		vector<int> logTable;
		vector<int> antilogTable;
		const int gf_max_size = 256;
	public:
		Polynomial(){
			logTable.resize(gf_max_size);
			antilogTable.resize(gf_max_size);
		}
	/**
	This function calculates the log and anitlog which respect to
	Galois Field GF(256) 
	2^n = x
	if x > 255 then x^285
	if n > 255 then n%255
	Every number show falls between [0, 255] both inclusive
	It will consider two list of logs and antilogs between 0-255
	@return array
	*/
	tuple<vector<int>, vector<int>> logAndAntiLog();

	/**
	This function prints the logs values list
	**/
	int printGFTable(vector<int> logantilogTable);
	
	/**
	This function multiplies two exponent terms
	**/
	int expMultiply(int first_exp, int second_exp);

	/**
	This function divides the two exponent terms
	**/
	int expDivide(int first_exp, int second_exp);


	/**
	This function multiplies two polynomials
	**/
	tuple<vector<int>> polyMultiply(vector<int> first_poly, vector<int> second_poly);

	/**
	This function divides two polynomial vector's which is
	according to the GF field division

	**/
	tuple<vector<int>> polyDiv(vector<int> first_poly, vector<int> second_poly);

	/**
	This function generate EC codes words from degree
	**/
	tuple<map<int, vector<int>>,map<int, vector<int>>> generateECCodes(int degre, map<int, vector<int>> group_one_decimal, map<int, vector<int>> group_two_decimal);

	/**
	This function converts the binary encoded data string to integer
	**/
	tuple<vector<int>> convertEncodedBinaryToDecimal(vector<string> split_encoded_data_in_groups);

	/**
	This function will interleave the blocks code words like,
	block 1: 1 3
	block 2: 2 4
	block 3: 5 6
	block 4: 7 8
	then,
	interleave list: 1, 2, 5, 7, 3, 4, 6, 8
	**/
	tuple<vector<int>> interleaveDataCodewords(map<int, vector<int>> group_one_decimal, map<int, vector<int>> group_two_decimal);
	

	/**
	This function will interleave the blocks error code words like,
	block 1: 1 3
	block 2: 2 4
	block 3: 5 6
	block 4: 7 8
	then,
	interleave list: 1, 2, 5, 7, 3, 4, 6, 8
	**/
	tuple<vector<int>> interleaveECCodewords(map<int, vector<int>> group_one_ec_codes, map<int, vector<int>> group_two_ec_codes);



};
