#include<iostream>
#include<vector>
#include<string>
#include<math.h>
#include<tuple>
#include<map>
#include<fstream>
#include<algorithm>
#include<climits>

using namespace std;

enum ErrorCorrectionLevels { 
    LOW = 1, 
    MID, 
    QUARTER, 
    HIGH
};
enum DataType{
    NUMERIC = 1, 
    ALPHANUMERIC, 
    BINARY, 
    KANJI,
    ECI
};

class Rules{
    private:
        string msg = "";
        int msg_len = INT_MIN;
        int msg_len_in_bits = 0;
        int ec_level = 1;
        int modules = 0;
        int total_modules = 0;
        int total_codewords = 0;
        int ec_codewords = 0;
        int data_codewords = 0;
        int original_msg_bits_cnt = 0;
        int original_mode_cci_num_cnt = 0;
        int original_mode_cci_num_terminator_cnt = 0;
        int original_mode_cci_num_terminator_grouped_cnt = 0;
        int original_mode_cci_num_terminator_grouped_padded_cnt = 0;
        int character_capacity = 0;
		int total_data_bits = 0;
        int mode = 0, mode_type=3;
        int version_num = 1;
        string mode_bits = "";
        int cci_num = 0;
        int encoded_data_bits_cnt = 0;
        string cci_num_bits_padded = "";
        int calculated_msg_data_bits = 0;
        map<int, map<string, string>> parsed_look_up_table;
        vector<string> binary_encoded_data;
        vector<string> binary_encoded_data_with_terminator;
        vector<string> binary_encoded_data_grouped;
        vector<string> binary_encoded_data_grouped_padded;
        vector<string> binary_encoded_data_cci_num_mode_bits;
		
		vector<int> logTable;
		vector<int> antilogTable;	

		bool is_group_one_filled = false;
		bool is_group_two_filled = false;
		int no_of_blocks_in_group_one = 0;
		int no_of_blocks_in_group_two = 0;
		map<int, vector<string>> group_one;
		map<int, vector<string>> group_two;	
		map<int, vector<int>> group_one_decimal;
		map<int, vector<int>> group_two_decimal;
		map<int, vector<int>> group_one_ec_codes;
		map<int, vector<int>> group_two_ec_codes;

		vector<vector<int>> qr_matrix;

		/**
         * Step 1:
         * This function check the type of
         * text 
         * 1. Numeric       - [0-9]
         * 2. Alphanumeric  - [All the uppercase,[0-9],symbols '$','%','*','+','-','.','/',':',' ']
         * 3. Binary        - [All the UTF-8 characters]
         * 4. Kanji         - [Mostly used for japanese characters]
         */
        tuple<int> textType(string message);
        bool isNumeric(string &message);
        bool isAlphaNumeric(string &message);
        bool isBinary(string &message);
        bool Kanji(string &message);
        /**
         * Step 2.1 & 2.2:
         * This function calculates the max 
         * characters which is hold on basis of
         * QR version and Error correction level
         * 1. There are 4 EC level - L,M,Q,H with their respective
         * EC percentages L-7%, M-15%, Q-25%, H-30%
         * 2. There are 1-40 QR versions
         *    
         */
        tuple<int, double> errorCorrectionLevel(int ec_level);
        tuple<int> qrVersion(string message, int ec_level, double ec_level_per);
        tuple<int> calculateQRVersion(int version_num, string msg, int ecc_level, double ecc_level_per);
        tuple<int, int> qrModules(int version);
        tuple<int> qrCodeWords(int version_num, int ec_level);
        tuple<int> qrECCodeWords(int version_num, int ec_level);
        tuple<int> qrDataCodeWords(int version_num, int total_modules, int total_codewords);
        tuple<int> qrDataBits(int data_codewords);
        tuple<int> messageDataBits(string msg, int version_num);
        tuple<int> numericEncodeData(string msg);
        tuple<int> alphanumericEncodeData(string msg);
        tuple<int> binaryEncodeData(string msg);
        tuple<int> kanjiEncodeData(string msg);
        tuple<int, string> qrTypeMode(int mode_type);
        tuple<int> qrCharacterCountIndicator(int version_num);
        tuple<int> qrCCIVersion1To9(int mode_type);
        tuple<int> qrCCIVersion10To26(int mode_type);
        tuple<int> qrCCIVersion27To40(int mode_type);
        tuple<int> calculateCodeWordsFromBits(int mode_type, int total_bits);
        tuple<string> qrConvertToBits(string msg);
        tuple<int, string, vector<int>> qrGetBinaryBitsList(int str_num);
        tuple<string> numericEncodeToBits(string msg);
        tuple<vector<string>> groupNumericTypeDataInThree(string msg);
        tuple<vector<string>> calculateBinaryBitsForNumericType(vector<string> group_of_3);
        tuple<string> alphanumericEncodeToBits(string msg);
        void printBinaryEncodedData(vector<string> binary_encoded_data);
        tuple<string> qrPaddedCharacterCountIndicator(string msg);
        tuple<vector<string>> mergeDataAndCCINumAndMode();
		tuple<string> addTerminatorBits();
        tuple<vector<string>> qrGroupDataIn8Bits();
        tuple<string> qrPaddRemainingBits();
		
		tuple<map<int, vector<string>>, map<int, vector<string>>> splitEncodedDataInGroups();
		tuple<map<int, vector<int>>, map<int, vector<int>>> convertBlockBinaryToDecimal();
		tuple<int> convertBinaryToInteger(string binary_string);

        tuple<string, vector<string>> readFile(string file_url);
        tuple<int> createLookUpTableKey(int version_num, int ecc_level);
        tuple<int> readLookUpTable();
        tuple<map<int, map<string, string>>> parseLookFileData(string file_data, vector<string> file_vector);
        tuple<string> fetchLookUpTableData(int lookup_key_id, string lookup_key);
    	
		/*
		Part - 4
		Interleaving process - Data codewords & EC Code words 
		*/


		/*
		Part - 5
		Module Placemenet - Finder Patterns, Timing Patterns, Separators, Dark Module, Alignment Patterns 
		*/
		tuple<vector<vector<int>>> qrMatrixReserve();
		tuple<vector<vector<int>>> finderPatternAlignment();
		tuple<vector<vector<int>>> separatorPatternAlignment();
		tuple<vector<vector<int>>> timingPatternAlignment();
		tuple<vector<vector<int>>> darkModuleAlignment();
		tuple<vector<vector<int>>> alignmentPatternAlignment();


	public:
        // Rules(string msg="", int ec_level=1){
        //     this->msg = msg;
        //     this->ec_level = ec_level;
        // }

        tuple<int> checkTextType(string message=NULL);
        tuple<int> encodeData(string message, int type=0);
		tuple<int> generateECCodes();
		tuple<int> interLeaveDataAndECCodeWords();
		tuple<int> modulePlacement();
};
