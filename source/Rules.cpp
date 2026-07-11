#include"Rules.h"
#include"Polynomial.h"

// Rules(string msg="", int ec_level=1){
//     this->msg = msg;
//     this->ec_level = ec_level;
// }


/**
 * ASCII Numeric digits
 * 96-105
 */
bool Rules::isNumeric(string &message){
    bool is_numeric = true;
    try{
        for(char ch : message){
            if(is_numeric == false){
                break;
            }
            int ascii_value = (ch+'0');
            if(ascii_value >= 96 && ascii_value <= 105){
                continue;
            }
            is_numeric = false;
        }
    }catch(exception& e){
        std::cerr << e.what() << '\n';
        is_numeric = false;
    }
    return is_numeric;
    
}

/**
 * ASCII 
 * Uppercase letter - 113-138
 * Numeric - 96-105
 * Symbols
 * '$'-84, '%'-85, '*'-90,'+'-91
 * '-'-93, '.'-94, '/'-95, ':'-106
 * ' '-80
 */
bool Rules::isAlphaNumeric(string &message){
    int symbolsASCII[] = {80,84,85,90,91,93,94,95,106};
    bool is_valid = true;
    try{
        for(char ch : message){
            if(is_valid == false){
                break;
            }
            int ascii_value = (ch+'0');    
            string temp = "";
            temp += ch;
            if((ascii_value >= 113 && ascii_value <= 138) || (Rules::isNumeric(temp))){
                continue;
            }
            // cout<<"Char: "<<ch<<" "<<ascii_value<<endl;
            bool is_symbol = false;
            for(int x: symbolsASCII){
                if(x == ascii_value){
                    is_symbol = true;
                    break;
                }
            }
            is_valid = is_symbol;
        }
        // cout<<"Is Valid: "<<is_valid<<endl;
    }catch(exception& e){
        std::cerr << e.what() << '\n';
        is_valid = false;
    }
    return is_valid;
}
/**
 * All characters which are in UTF-8
 * are binary character
 * link: https://en.wikipedia.org/wiki/UTF-8
 */
bool Rules::isBinary(string &message){
    bool is_valid = true;
    try{
        
        const unsigned char * bytes = (const unsigned char *)message.c_str();
        unsigned int cp;
        int num;

        while (*bytes != 0x00){
            if ((*bytes & 0x80) == 0x00){
                // U+0000 to U+007F 
                cp = (*bytes & 0x7F);
                num = 1;
            }else if ((*bytes & 0xE0) == 0xC0){
                // U+0080 to U+07FF 
                cp = (*bytes & 0x1F);
                num = 2;
            }else if ((*bytes & 0xF0) == 0xE0){
                // U+0800 to U+FFFF 
                cp = (*bytes & 0x0F);
                num = 3;
            }else if ((*bytes & 0xF8) == 0xF0){
                // U+10000 to U+10FFFF 
                cp = (*bytes & 0x07);
                num = 4;
            }else{
                return false;
            }
            bytes += 1;
            for (int i = 1; i < num; ++i){
                if ((*bytes & 0xC0) != 0x80)
                    return false;
                cp = (cp << 6) | (*bytes & 0x3F);
                bytes += 1;
            }

            if ((cp > 0x10FFFF) ||
                ((cp >= 0xD800) && (cp <= 0xDFFF)) ||
                ((cp <= 0x007F) && (num != 1)) ||
                ((cp >= 0x0080) && (cp <= 0x07FF) && (num != 2)) ||
                ((cp >= 0x0800) && (cp <= 0xFFFF) && (num != 3)) ||
                ((cp >= 0x10000) && (cp <= 0x1FFFFF) && (num != 4))){
                is_valid = false;
            }
            
        }

        
    }catch(exception& e){
        std::cerr << e.what() << '\n';
        is_valid = false;
    }
    return is_valid;
}

/**
 * Get the EC level and its percentage of
 * which it can reterieve data
 */
tuple<int, double> Rules::errorCorrectionLevel(int ec_level){
    double ec_level_per = -1;
    try{
        // ec_level = ECC_LEVEL;
        switch(ec_level){
            case ErrorCorrectionLevels::LOW:
            default:
                ec_level_per = 7;
            break;
            case ErrorCorrectionLevels::MID:
                ec_level_per = 15;
            break;
            case ErrorCorrectionLevels::QUARTER:
                ec_level_per = 25;
            break;
            case ErrorCorrectionLevels::HIGH:
                ec_level_per = 30;
            break;
        }
        ec_level_per = (ec_level_per/100);
    }catch(exception &e){
        cout<<e.what()<<endl;


    }
    return make_tuple(ec_level,ec_level_per);
}

/**
 * Get the mode by the message type
 * @param int mode_type
 * @return array
 * All the QR version data types have mode as 4 bits
 */
tuple<int, string> Rules::qrTypeMode(int mode_type=0){
    int mode = 4;
    if(mode_type == 0){
        mode_type = this->mode_type;
    }
    this->mode = mode;
    string mode_bits = "";
    try{
        /* code */
        switch(mode_type){
            case DataType::NUMERIC:
                mode_bits = "0001";
            break;
            case DataType::ALPHANUMERIC:
                mode_bits = "0010";
            break;
            default:
            case DataType::BINARY:
                mode_bits = "0100";
            break;
            case DataType::KANJI:
                mode_bits = "1000";
            break;
            case DataType::ECI:
                mode_bits = "0111";
            break;
        }
        this->mode_bits = mode_bits;
    }catch(exception& e){
        std::cerr << e.what() << '\n';
    }
    return make_tuple(mode, mode_bits);
}



/**
 * Get the Character Count Indicator
 */
tuple<int> Rules::qrCharacterCountIndicator(int version_num){
    int cci_num = 0;
    try{
        /* code */
        int batch = 1;
        /*
        if(version_num >= 1 && version_num <= 9){
            batch = 1;
        }else
        */ 
        if(version_num >= 10 && version_num <= 26){
            batch = 2;
        }else if(version_num > 27){
            batch = 3;
        }
        int mode_type = this->mode_type;
        switch(batch){
            case 1:
                tie(cci_num) = Rules::qrCCIVersion1To9(mode_type);
            break;
            case 2:
                tie(cci_num) = Rules::qrCCIVersion10To26(mode_type);
            break;
            case 3:
                tie(cci_num) = Rules::qrCCIVersion27To40(mode_type);
            break;
        }
    }catch(exception& e){
        std::cerr << e.what() << '\n';
    }
    cout<<"Character Count Indicator: "<<cci_num<<endl;
    return make_tuple(cci_num);
}

/**
 * Get the Character count indicator for QR verion 1 to 9
 * @return array
 * Mode Type
 * 1. Numeric: 10 bits
 * 2. Alphanumeric: 9 bits
 * 3. Binary(Byte): 8 bits
 * 4. Kanji: 8 bits
 * 
 */
tuple<int> Rules::qrCCIVersion1To9(int mode_type){
    int cci_num = 0;
    if(mode_type == 0){
        mode_type = this->mode_type;
    }
    try{
        /* code */
        switch(mode_type){
            case DataType::NUMERIC:
                cci_num = 10;
            break;
            case DataType::ALPHANUMERIC:
                cci_num = 9;
            break;
            default:
            case DataType::BINARY:
                cci_num = 8;
            break;
            case DataType::KANJI:
                cci_num = 8;
            break;
        }
        this->cci_num = cci_num;
    }catch(exception& e){
        std::cerr << e.what() << '\n';
    }
    return make_tuple(cci_num);
}
/**
 * Get the Character count indicator for QR verion 10 to 26
 * @return array
 * Mode Type
 * 1. Numeric: 12 bits
 * 2. Alphanumeric: 11 bits
 * 3. Binary(Byte): 16 bits
 * 4. Kanji: 10 bits
 * 
 */
tuple<int> Rules::qrCCIVersion10To26(int mode_type){
    int cci_num = 0;
    if(mode_type == 0){
        mode_type = this->mode_type;
    }
    try{
        /* code */
        switch(mode_type){
            case DataType::NUMERIC:
                cci_num = 12;
            break;
            case DataType::ALPHANUMERIC:
                cci_num = 11;
            break;
            default:
            case DataType::BINARY:
                cci_num = 16;
            break;
            case DataType::KANJI:
                cci_num = 10;
            break;
        }
        this->cci_num = cci_num;
    }catch(exception& e){
        std::cerr << e.what() << '\n';
    }
    return make_tuple(cci_num);
}

/**
 * Get the Character count indicator for QR verion 27 to 40
 * @return array
 * Mode Type
 * 1. Numeric: 14 bits
 * 2. Alphanumeric: 13 bits
 * 3. Binary(Byte): 16 bits
 * 4. Kanji: 12 bits
 * 
 */
tuple<int> Rules::qrCCIVersion27To40(int mode_type){
    int cci_num = 0;
    if(mode_type == 0){
        mode_type = this->mode_type;
    }
    try{
        /* code */
        switch(mode_type){
            case DataType::NUMERIC:
                cci_num = 14;
            break;
            case DataType::ALPHANUMERIC:
                cci_num = 13;
            break;
            default:
            case DataType::BINARY:
                cci_num = 16;
            break;
            case DataType::KANJI:
                cci_num = 12;
            break;
        }
        this->cci_num = cci_num;
    }catch(exception& e){
        std::cerr << e.what() << '\n';
    }
    return make_tuple(cci_num);
}

/**
 * This function is the final step to calculate the
 * unreserved code words 
 * @param int mode_type
 * @param int total_bits
 * @return array
 * This function returns the calculted code words from bits and 
 * mode type
 */
tuple<int> Rules::calculateCodeWordsFromBits(int mode_type, int total_bits){
    int calculated_codewords = 0; 
    try{
        /* code */
        if(mode_type == 0){
            mode_type = this->mode_type;
        }
        int chunks =0, rem = 0, extra = 0;
        switch(mode_type){
            case DataType::NUMERIC:
                chunks = total_bits/10;
                rem = total_bits%10;
                extra = 0;
                if(rem >= 7){ 
                    extra = 2;
                }else if(rem >= 4) {
                    extra = 1;
                }
                calculated_codewords = (3*chunks)+extra;
            break;
            case DataType::ALPHANUMERIC:
                chunks = total_bits/11;
                rem = total_bits%11;
                extra = (rem>=6?1:0);
                calculated_codewords = (2*chunks)+extra;
            break;
            default:
            case DataType::BINARY:
                calculated_codewords = total_bits/8;
            break;
            case DataType::KANJI:
                calculated_codewords = total_bits/13;
            break;
        }
    }catch(exception& e){
        std::cerr << e.what() << '\n';
    }
    return make_tuple(calculated_codewords);
}

/**
 * This function encode the numeric data
 * @param string msg
 * @return array
 */
tuple<int> Rules::numericEncodeData(string msg){
    int calculated_bits = 0;
    try{
        /* code */
        int group_of_3  = 0, rem = 0;
        int msg_len = msg.length();
        group_of_3 = msg_len/3;
        rem = msg_len%3;
        calculated_bits = group_of_3*10;
        if(rem == 2){
            calculated_bits += 7;
        }else if(rem == 1){
            calculated_bits += 4;
        }
    }catch(exception& e){
        std::cerr << e.what() << '\n';
    }
    // cout<<"Numeric Calculated Bits: "<<calculated_bits<<endl;
    return make_tuple(calculated_bits);
}

/**
 * This function encode the alphanumeric data
 * @param string msg
 * @return array
 */
tuple<int> Rules::alphanumericEncodeData(string msg){
    int calculated_bits = 0;
    try{
        /* code */
        int group_of_2  = 0, rem = 0;
        int msg_len = msg.length();
        group_of_2 = msg_len/2;
        rem = msg_len%2;
        calculated_bits = group_of_2*11;
        if(rem == 1){
            calculated_bits += (rem*6);
        }
    }catch(exception& e){
        std::cerr << e.what() << '\n';
    }
    return make_tuple(calculated_bits);
}

/**
 * This function encode the numeric,alphanumeric,lowercase,uppercase, and other data which cannot be encoded in previous mode type of numeric and alphanumeric
 * @param string msg
 * @return array
 */
tuple<int> Rules::binaryEncodeData(string msg){
    int calculated_bits = 0;
    try{
        /* code */
        int msg_len = msg.length();
        calculated_bits = (msg_len*8);
    }catch(exception& e){
        std::cerr << e.what() << '\n';
    }
    return make_tuple(calculated_bits);
}


/**
 * This function calculate the msg data bits according to the
 * mode type
 * @param string msg
 * @param int version_num
 * @return array
 */
tuple<int> Rules::messageDataBits(string msg, int version_num){
    int total_bits = 0;
    try{
        /* code */
        int mode_type = this->mode_type;
        switch(mode_type){
            case DataType::NUMERIC:
                tie(total_bits) = Rules::numericEncodeData(msg);
            break;
            case DataType::ALPHANUMERIC:
                tie(total_bits) = Rules::alphanumericEncodeData(msg);
            break;
            default:
            case DataType::BINARY:
                tie(total_bits) = Rules::binaryEncodeData(msg);
            break;
            case DataType::KANJI:
            break;
        }
        this->original_msg_bits_cnt = total_bits;
        cout<<"Calculted Original Bits: "<<this->original_msg_bits_cnt<<endl;
        total_bits += (this->mode+this->cci_num);
        this->original_mode_cci_num_cnt = total_bits;
        cout<<"Calculted Original Bits Plus Mode and CCI num: "<<this->original_mode_cci_num_cnt<<endl;
    }catch(exception& e){
        std::cerr << e.what() << '\n';
    }
    return make_tuple(total_bits);
}

/**
 * This function group the data in group of 3, it is used in numeric type case
 * @param string msg
 * @return tuple
 */
tuple<vector<string>> Rules::groupNumericTypeDataInThree(string msg){
    vector<string> group_of_3;
    try{
        /* code */
        int cnt = 1;
        string group_3_str = "";
        for(char ch: msg){
            if(cnt > 3){
                group_of_3.push_back(group_3_str);
                cnt = 1;
                group_3_str = "";
            }
            group_3_str += ch;
            cnt = cnt+1;
        }
        if(group_3_str != ""){
            group_of_3.push_back(group_3_str);
            group_3_str = "";
        }
    }catch(exception& e){
        std::cerr << e.what() << '\n';
        group_of_3.clear();
    }
    return make_tuple(group_of_3);
}

/**
 * This function does the calculation of converting the groups of numeric type data in binary format
 * @param 
 * 
 */
tuple<vector<string>> Rules::calculateBinaryBitsForNumericType(vector<string> group_of_3){
    vector<string> binary_group_of_3_str_list;
    try{
        vector<vector<int>> binary_group_list;
        int encoded_data_bits_cnt = 0;
        for(string x: group_of_3){
            int str_num = stoi(x);
            int rem_bits = 0;
            string group_of_3_str_binary = "";
            vector<int> rem_list;
            tie(rem_bits, group_of_3_str_binary, rem_list) = this->qrGetBinaryBitsList(str_num);
            reverse(rem_list.begin(), rem_list.end());
            binary_group_list.push_back(rem_list);
            int diff = 0;
            string add_diff = "";
            int group_3_len = group_of_3_str_binary.length();
            encoded_data_bits_cnt += group_3_len;
            if(x.length() == 3){
                diff = (10-group_3_len);
            }else if(x.length() == 2){
                diff = (7-group_3_len);
            }else{
                diff = (4-group_3_len);
            }
            while(diff > 0){
                add_diff += '0';
                diff = diff-1;
            }
            group_of_3_str_binary = (add_diff+group_of_3_str_binary);
            binary_group_of_3_str_list.push_back(group_of_3_str_binary);            
        }
        this->encoded_data_bits_cnt = encoded_data_bits_cnt;
    }catch(exception &e){

    }
    return make_tuple(binary_group_of_3_str_list);
}


/**
This function converts the string number to binary bits
*/
tuple<int, string, vector<int>> Rules::qrGetBinaryBitsList(int str_num){
    vector<int> rem_list;
    int rem_bits = 0;
    string rem_bits_str = "";
    try{
        while(true){
            int rem = str_num%2;
            int quo = str_num/2;
            rem_list.push_back(rem);
            if(quo == 0){
                break;
            }
            str_num = quo;
        }
        reverse(rem_list.begin(), rem_list.end());
        for(int rem: rem_list){
            rem_bits = (rem_bits*10)+rem;
        }
        for(int y: rem_list){
            rem_bits_str += (y+'0');
        }
        this->msg_len_in_bits = rem_bits;
    }catch(exception& e){

    }
    return make_tuple(rem_bits, rem_bits_str, rem_list);
}

/**
This function add terminator bits max upto to 4 bits if the length of encoded data bits is smaller than required total data bits
*/
tuple<string> Rules::addTerminatorBits(){
    int max_bits = 4;
    int cnt = 0;
    string terminator = "";
    try{
        int total_data_bits = this->total_data_bits;
        int encoded_data_bits_cnt = this->encoded_data_bits_cnt;
        while(cnt < 4){
            if(encoded_data_bits_cnt >= total_data_bits){
                break;
            }
            terminator += '0';
            cnt = cnt+1;
        }
        if(terminator != ""){
            vector<string> binary_encoded_data = this->binary_encoded_data_cci_num_mode_bits;  //this->binary_encoded_data;
            int data_len = binary_encoded_data.size();
            string last_elem = binary_encoded_data[data_len-1];
            last_elem += terminator;
            binary_encoded_data[data_len-1] = last_elem;
            this->binary_encoded_data_with_terminator = binary_encoded_data;
        }
        this->original_mode_cci_num_terminator_cnt = (this->original_mode_cci_num_cnt+(terminator.length()));
        cout<<"Original With Mode, CCI Num and terminator: "<<this->original_mode_cci_num_terminator_cnt<<endl;
        cout<<"Terminator: "<<terminator<<endl;
    	cout<<"Data of terminator Bits: "<<endl;
		this->printBinaryEncodedData(this->binary_encoded_data_with_terminator);
	}catch(exception& e){

    }
    return make_tuple(terminator);
}

/**
This function divides the encoded data bits in group of 8 bits and add 0's at the end to make the bits the multiple of 8 
*/
tuple<vector<string>> Rules::qrGroupDataIn8Bits(){
    int max_group_size = 8;
    vector<string> binary_encoded_data_grouped;
    try{
        vector<string> binary_encoded_data_with_terminator = this->binary_encoded_data_with_terminator;
        string prev_bits = "";
        int pending_bits_cnt = 0;
        int encoded_data_len = binary_encoded_data_with_terminator.size();
		string encoded_data_bits_str = "";
        for(int x=0; x<encoded_data_len; x++){
            string bits_string = binary_encoded_data_with_terminator[x];
            encoded_data_bits_str += bits_string;
			/*
			int bits_len = bits_string.length();
            int cnt = 0;
            string tmp_str = "";
            tmp_str += prev_bits;
            prev_bits = "";
            int threshold = (max_group_size-pending_bits_cnt);
            pending_bits_cnt = 0;
            for(char ch: bits_string){
                if(cnt < threshold){
                    tmp_str += ch;
                }else {
                    prev_bits += ch;
                    pending_bits_cnt = (pending_bits_cnt+1);
                }
                cnt = cnt+1;
            }
            binary_encoded_data_grouped.push_back(tmp_str);
        	*/
		}
		cout<<"Merged Encoded Data: "<<encoded_data_bits_str<<endl;
		/*
        if(pending_bits_cnt > 0){
            cout<<"Pending Bits count: "<<pending_bits_cnt<<endl;
            string padded_str = "";
            if(pending_bits_cnt > max_group_size){
                int y = 0;
                string tmp_str = "";
                for(int x=0; x<pending_bits_cnt; x++){
                    if(x < max_group_size){
                        padded_str += prev_bits[x];
                    }else{
                        tmp_str += prev_bits[x];
                        y = y+1;
                    }
                }
                binary_encoded_data_grouped.push_back(padded_str);
                pending_bits_cnt = y;
                padded_str = tmp_str;
            }else{
                padded_str = prev_bits;
            }
            this->original_mode_cci_num_terminator_grouped_cnt = this->original_mode_cci_num_terminator_cnt;
            if(pending_bits_cnt < max_group_size){
                int diff = (max_group_size-pending_bits_cnt);
                this->original_mode_cci_num_terminator_grouped_cnt = this->original_mode_cci_num_terminator_grouped_cnt+diff;
                while(diff > 0){
                    padded_str += '0';
                    diff = diff-1;
                }
            }
            binary_encoded_data_grouped.push_back(padded_str);
        }
		*/
		int grp_cnt = 1;
		string tmp_str = "";
		for(char str_ch: encoded_data_bits_str){
			if(grp_cnt == max_group_size){
				tmp_str += str_ch;
				binary_encoded_data_grouped.push_back(tmp_str);
				grp_cnt = 1;
				tmp_str = "";
				continue;
			}
			tmp_str += str_ch;
			grp_cnt = grp_cnt+1;
		}
		string padded_str = "";
		this->original_mode_cci_num_terminator_grouped_cnt = this->original_mode_cci_num_terminator_cnt;
		if(tmp_str != ""){
			string pend_str = "";
			int pend_cnt = max_group_size-grp_cnt;
			this->original_mode_cci_num_terminator_grouped_cnt = this->original_mode_cci_num_terminator_grouped_cnt+pend_cnt;
			while(pend_cnt > 0){
				padded_str += '0';
				pend_cnt = pend_cnt-1;
			}
			tmp_str += padded_str;
			binary_encoded_data_grouped.push_back(tmp_str);
		}
		
        this->printBinaryEncodedData(binary_encoded_data_with_terminator);
        this->binary_encoded_data_grouped = binary_encoded_data_grouped;
        cout<<"Grouped Encoded data: "<<endl;
        this->printBinaryEncodedData(this->binary_encoded_data_grouped);
    }catch(exception& e){

    }
    return make_tuple(binary_encoded_data_grouped);
}

/**
This function pad's the remianing bits
*/
tuple<string> Rules::qrPaddRemainingBits(){
    string padded_bits = "";
    //236
    const string padding_bits_236 = "11101100";
    const string padding_bits_17 = "00010001";
    try{
        int diff = 0;
		const int max_bits = 8;
        int diff_grouped = 0;
        int diff_grouped_without_mode = 0;
        vector<string> padded_bits_list;
        vector<string> binary_encoded_data_grouped_padded;
        vector<string> binary_encoded_data_grouped = this->binary_encoded_data_grouped;
        cout<<this->total_data_bits<<" "<<this->original_mode_cci_num_terminator_grouped_cnt<<endl;
        diff = (this->total_data_bits-this->original_mode_cci_num_terminator_grouped_cnt);
        this->original_mode_cci_num_terminator_grouped_padded_cnt = this->original_mode_cci_num_terminator_grouped_cnt;
        /* This will add zero is any remaining bits are not multiple of eight */
		vector<string> binary_encoded_data_grouped_padded_rem;
		for(string eight_bits: binary_encoded_data_grouped){
			int bits_len = eight_bits.length();
			int bit_diff = (max_bits-bits_len);
			if(bit_diff > 0){
				while(bit_diff > 0){
					eight_bits += '0';
					bit_diff = bit_diff-1;
				}
			}
			binary_encoded_data_grouped_padded_rem.push_back(eight_bits);
		}
		binary_encoded_data_grouped = binary_encoded_data_grouped_padded_rem;

		if(diff > 0){
            diff_grouped = (diff/8);
            cout<<"Diff: "<<diff<<endl;
            //int diff_grouped_without_mode = (diff_grouped-4);
			int diff_grouped_without_mode = diff_grouped;
            cout<<"Diff Grouped: "<<diff_grouped_without_mode<<endl;
            int jump = 2;//(8*2);
            int jump_cnt = 1;
			while(diff_grouped_without_mode > 0){
                padded_bits_list.push_back(padding_bits_236);
                padded_bits_list.push_back(padding_bits_17);
                //cout<<"Jump Cnt: "<<jump_cnt<<" "<<diff_grouped_without_mode<<endl;
				diff_grouped_without_mode = diff_grouped_without_mode-jump;
            }
            // cout<<"<!-------!>"<<endl;
            this->printBinaryEncodedData(padded_bits_list);
            for(string pad_str: padded_bits_list){
                this->original_mode_cci_num_terminator_grouped_cnt += 8;
                binary_encoded_data_grouped.push_back(pad_str);
            }
        }
        this->binary_encoded_data_grouped_padded = binary_encoded_data_grouped;
        cout<<"Last Padded: "<<this->original_mode_cci_num_terminator_grouped_padded_cnt<<endl;
        cout<<"<!-------!>"<<endl;
        this->printBinaryEncodedData(this->binary_encoded_data_grouped_padded);
    }catch(exception& e){

    }
    return make_tuple(padded_bits);
}


/**
 * This function convert the numeric data(string msg) to binary
 * @param string msg
 * @return array
 * Group of 3: 10 bits
 * Group of 2: 7 bits
 * Group of 1: 4 bits
 */
tuple<string> Rules::numericEncodeToBits(string msg){
    string data_bits = "";
    try{
        /* code */
        vector<string> group_of_3;
        vector<string> binary_group_of_3_str_list;
        int cnt = 1;
        tie(group_of_3) = this->groupNumericTypeDataInThree(msg);
        tie(binary_group_of_3_str_list) = this->calculateBinaryBitsForNumericType(group_of_3);
        /*
        for(vector<int> x: binary_group_list){
            for(int y: x){
                cout<<y;
            }
            cout<<endl;
        }
        */
       this->binary_encoded_data = binary_group_of_3_str_list;
       this->printBinaryEncodedData(this->binary_encoded_data); 
       cout<<"Mode Bits: "<<this->mode_bits<<endl; 
       cout<<"Character Count Indicator bits: "<<this->cci_num<<endl;
    }catch(exception& e){
        std::cerr << e.what() << '\n';
    }
    return make_tuple(data_bits);
}

/**
This function paddes the character count indicator
 */
tuple<string> Rules::qrPaddedCharacterCountIndicator(string msg){
    string cci_num_bits_padded = "";
    try{
        vector<int> rem_list;
        int msg_len = msg.length();
        int rem_bits = 0;
        string rem_bits_str = "";
        tie(rem_bits, rem_bits_str, rem_list) = this->qrGetBinaryBitsList(msg_len);
        /*
        for(int x: rem_list){
            cout<<x<<endl;
        }
        */
        cout<<"Rem Bits: "<<rem_bits<<endl;
        cout<<"Rem Bits String: "<<rem_bits_str<<endl;
        int cci_num = this->cci_num;
        int present_bits = rem_bits_str.length();
        int diff = (cci_num-present_bits);
        while(diff > 0){
            cci_num_bits_padded += '0';
            diff = diff-1;
        }
        cci_num_bits_padded += rem_bits_str;
        this->cci_num_bits_padded = cci_num_bits_padded;
        cout<<"CCI Bits Padded: "<<this->cci_num_bits_padded<<endl;
    }catch(exception& e){

    }
    return make_tuple(cci_num_bits_padded);
}

/**
Print Binary encoded data
 */
void Rules::printBinaryEncodedData(vector<string> binary_encoded_data){
    cout<<"Binary Encoded Data: "<<endl;
    for(string tmp_str: binary_encoded_data){
        cout<<tmp_str<<endl;
    }
    return;
}


/**
 * Get the QR version
 * @param string message
 * @param int ec_level
 * @param double ec_level_per
 */
tuple<int> Rules::qrVersion(string message, int ec_level, double ec_level_per){
	int version_num = 1;
    try{
		int idx = 0;
		//
		int msg_len = message.length();
        for(int x=1; x<=40; x++){
            int calculated_bits = 0;
            // cout<<"Version "<<x<<endl;
            Rules::calculateQRVersion(x, message, ec_level, ec_level_per);
            tie(calculated_bits) = Rules::messageDataBits(message, x);
            //cout<<"Total -- Bits: "<<this->total_data_bits<<endl;
			//if(calculated_bits <= this->total_data_bits){
			if(msg_len <= this->character_capacity){
                version_num = x;
                break;
            }
            // cout<<"<!----->"<<endl;
        }
        this->version_num = version_num;
       	//map<int, map<string, string>> parsed_look_up;
		//map<string, string> parsed_look_up_data;
		//tie(idx) = Rules::createLookUpTableKey(this->version_num, this->ec_level);	
        //string look_up_key = "data_code_words";
        //string data_codewords_str  = "";
        //tie(data_codewords_str) = Rules::fetchLookUpTableData(idx, look_up_key);
        //int data_codewords = stoi(data_codewords_str);
		//this->data_codewords = data_codewords;
	}catch(exception &e){
		//
	}
	return make_tuple(version_num);
}

/**
 * General function to convert the msg to bits by its mode type
 * @param string msg
 * @return array
 */
tuple<string> Rules::qrConvertToBits(string msg){
    string total_bits = "";
    try{
        /* code */
        string calculated_bits = "";
        switch(this->mode_type){
            case DataType::NUMERIC:
                tie(calculated_bits) = Rules::numericEncodeToBits(msg);
            break;
        }
    }catch(exception& e){
        std::cerr << e.what() << '\n';
    }
    return make_tuple(total_bits);
}

/** 
 * Calculate the modules
 * @param int version
 * @return array
 */
tuple<int, int> Rules::qrModules(int version=1){
    int module_per_side = 17;
    int total_modules = 0;
    try{
        module_per_side += (4*version);
        total_modules = (module_per_side*module_per_side);
        this->modules = module_per_side;
        this->total_modules = total_modules;
    }catch(exception& e){
        std::cerr << e.what() << '\n';
    }
    return make_tuple(module_per_side, total_modules);
    
}

/**
 * Calculate total codewords by total modules for a QR version
 * @param int version_num
 * @param int ec_level
 * @return array
 */
tuple<int> Rules::qrCodeWords(int version_num, int ec_level){
    int total_codewords = 0;
    try{
        int idx = 0;//(version_num*10)+ec_level;
        tie(idx) = Rules::createLookUpTableKey(version_num, ec_level);
        string look_up_key = "data_code_words";
        string code_word_str = "";
        tie(code_word_str) = Rules::fetchLookUpTableData(idx, look_up_key);
        total_codewords = stoi(code_word_str);
        this->total_codewords = total_codewords;
		this->data_codewords = total_codewords;
    }catch(exception& e){
        std::cerr << e.what() << '\n';
    }
    return make_tuple(total_codewords);
    
}

/**
 * Calculate the EC Codewords
 * @param int verion_num
 * @param int ec_level
 * @return array
 */
tuple<int>  Rules::qrECCodeWords(int version_num, int ec_level){
    int ec_codewords = 0;
    try{
        int idx = 0;
        tie(idx) = Rules::createLookUpTableKey(version_num, ec_level);
        string look_up_key = "ec_codewords_per_block";
        string ec_codeword_str = "";
        tie(ec_codeword_str) = Rules::fetchLookUpTableData(idx, look_up_key);
        ec_codewords = stoi(ec_codeword_str);
        this->ec_codewords = ec_codewords;
        // ec_codewords = round(total_codewords*ec_level_per);
    }catch(exception& e){
        std::cerr << e.what() << '\n';
    }
    return make_tuple(ec_codewords);
}

/**
 * Calculate the Data Codewords
 * @param int total_modules
 * @param int total_codewords
 * @return array
 */
tuple<int>  Rules::qrDataCodeWords(int version_num, int total_modules, int total_codewords){
    int character_capacity = 0;
    try{
        int codewords_bits = (total_codewords*8);
        int mode = 0, cci_num = 0;
        int sum_mode_cci_num = 0;
        int calculated_bits = 0;
        Rules::qrTypeMode();
        Rules::qrCharacterCountIndicator(version_num);
        // cout<<"Mode: "<<this->mode<<" CCI: "<<this->cci_num<<endl;
        sum_mode_cci_num = this->mode+this->cci_num;
        // cout<<"Sum: "<<sum_mode_cci_num<<endl;
        calculated_bits = (codewords_bits-sum_mode_cci_num);
        tie(character_capacity) = Rules::calculateCodeWordsFromBits(0, calculated_bits);
        // data_codewords = total_codewords-ec_codewords;
        //this->data_codewords = character_capacity;
		this->character_capacity = character_capacity;
		cout<<"Character Capacity: "<<this->character_capacity<<endl;
    }catch(exception& e){
        std::cerr << e.what() << '\n';
    }
    return make_tuple(character_capacity);
}

/**
 * Calculate the Data bits a QR version can hold
 * @param int data_codewords
 * @return array
 */
tuple<int> Rules::qrDataBits(int data_codewords){
    int data_bits = 0;
    try{
        data_bits = data_codewords*8;
        this->total_data_bits = data_bits;
    }catch(exception& e){
        std::cerr << e.what() << '\n';
    }
    return make_tuple(data_bits);
}

/**
 * Calculate the QR version can hold according to the
 * Error Correction Code(ECC)
 */
tuple<int> Rules::calculateQRVersion(int version_num, string msg, int ec_level, double ec_level_per){
    int qr_data_bits = 0;
    try{
        Rules::qrModules(version_num);
        // cout<<"Module: "<<this->modules<<" Total Module: "<<this->total_modules<<endl;
        Rules::readLookUpTable();
        Rules::qrCodeWords(version_num, ec_level);
        // cout<<"Total Codewords: "<<this->total_codewords<<endl;
        Rules::qrECCodeWords(version_num, ec_level);
        cout<<"ECC Codewords: "<<this->ec_codewords<<endl;
        Rules::qrDataCodeWords(version_num, this->total_modules, this->total_codewords);
        cout<<"Data Codewords: "<<this->data_codewords<<endl;
        Rules::qrDataBits(data_codewords);
        cout<<"Data Bits: "<<this->total_data_bits<<endl;
    
    }catch(exception& e){
        std::cerr << e.what() << '\n';
    }
    return make_tuple(qr_data_bits);
    
}

/**
 * Read the CSV File
 */
tuple<string, vector<string>> Rules::readFile(string file_url){
    string file_data;
    vector<string> file_vector;
    try{
        /* code */
        ifstream my_file(file_url);
        string myText = "";
        int version_cnt = 1;
        bool is_first = true;
        while (getline (my_file, myText)) {
            file_data += (is_first==false?"|":"");
            file_data += myText;
            file_vector.push_back(myText);
            is_first = false;
        }
        my_file.close();
    }catch(exception& e){
        std::cerr << e.what() << '\n';
    }
    return make_tuple(file_data, file_vector);
    
}
tuple<int> Rules::readLookUpTable(){
    int a;
    
    try{
        /* code */
        string file_url = "../data/files/qr_lookup_table.csv";
        string file_data;
        vector<string> file_vector;
        tie(file_data, file_vector) = Rules::readFile(file_url);
        // cout<<"File Data: "<<file_data;
        
        Rules::parseLookFileData(file_data, file_vector);
    }catch(exception& e){
        std::cerr << e.what() << '\n';
    }
    return make_tuple(a);
}

tuple<map<int, map<string, string>>> Rules::parseLookFileData(string file_data, vector<string> file_vector){
    map<int, map<string, string>> parsed_data;
    try{
        /* code */
        int version_cnt = 1;
        int ec_cnt = 1;
        bool is_first = true;
        string key_arr[7] = {"version_and_ec_level", "data_code_words", "ec_codewords_per_block", "no_of_blocks_in_group_1", "no_of_data_code_words_in_group_1", "no_of_blocks_in_group_2", "no_of_data_code_words_in_group_2"};
        for (string str: file_vector){
            if(is_first == true){
                is_first = false;
                continue;
            }
            if(ec_cnt > 4){
                version_cnt = version_cnt+1;
                ec_cnt = 1;
            }
            string tmp_str = "";
            vector<string> tokens;
            for(char ch: str){
                if(ch == ','){
                    tokens.push_back(tmp_str);
                    tmp_str = "";
                    continue;
                }
                tmp_str += ch;
            }
			if(tmp_str != ""){
				tokens.push_back(tmp_str);
				tmp_str = "";
			}
            // int idx = version_cnt*10+ec_cnt;
            int idx = 0;
            tie(idx) = Rules::createLookUpTableKey(version_cnt, ec_cnt);
            map<string, string> key_map;
            for(int x=0; x<tokens.size(); x++){
                key_map[key_arr[x]] = tokens[x];
            }
            parsed_data[idx] = key_map;
            ec_cnt = ec_cnt+1;
        }
        /*
        for(auto x: parsed_data){
            cout<<"Key: "<<x.first<<endl;
            map<string, string> y = x.second;
            for(auto z: y){
                cout<<z.first<<" - "<<z.second<<endl;
            }
        }
        */
        
    }catch(exception& e){
        std::cerr << e.what() << '\n';
    }
    this->parsed_look_up_table = parsed_data;
    return make_tuple(parsed_data);
}

tuple<string> Rules::fetchLookUpTableData(int lookup_key_id, string lookup_key){
    map<string, string> look_up_table;
    string lookup_value = "";
    try{
        /* code */
        look_up_table = this->parsed_look_up_table[lookup_key_id];
        lookup_value = look_up_table[lookup_key];
    }catch(exception& e){
        std::cerr << e.what() << '\n';
    }
    return make_tuple(lookup_value);
    
}

tuple<int> Rules::createLookUpTableKey(int version_num, int ecc_level){
    int look_up_key = 0;
    try{
        /* code */
        look_up_key = (version_num*10+ecc_level);
    }catch(exception& e){
        std::cerr << e.what() << '\n';
    }
    return make_tuple(look_up_key);
}

tuple<int> Rules::textType(string message){
    bool is_numeric = false, is_aplhaNumeric = false;
    bool is_binary = false, is_kanji = false;
    int data_type = -1;
    is_numeric = Rules::isNumeric(message);
    if(is_numeric){
        data_type = NUMERIC;
    }
    if(data_type == -1){
        is_aplhaNumeric = Rules::isAlphaNumeric(message);
        if(is_aplhaNumeric){
            data_type = ALPHANUMERIC;
        }
    }
    if(data_type == -1){
        is_binary = Rules::isBinary(message);
        if(is_binary){
            data_type = BINARY;
        }
    }
    
    /*
    if(data_type == -1){
        is_kanji = Rules::isKanji(message);
        if(is_kanji){
            data_type = KANJI;
        }
    }
    */
        
    return make_tuple(data_type);
}



	/**
	This function check and divides the binary encoded data in
	max 2 groups and min 1 groups with each group having
	specific binary encoded data
	**/
	tuple<map<int, vector<string>>, map<int, vector<string>>> Rules::splitEncodedDataInGroups(){
		//vector<string> split_encoded_data_in_groups;
		try{		
			int idx = 0;
			const int max_groups = 2;
			int cnt = 0;
			int encoded_cnt = 0;
			string look_up_key = "";
			vector<string> blocks_in_group_key_list;
			vector<string> data_codewords_in_group_key_list;
			vector<int> no_of_blocks_in_group_list;
			vector<int> no_of_data_codewords_in_block_list;
			vector<string> encoded_data_bits;
			//no_of_blocks_in_group_list.resize(2);
			//no_of_data_codewords_in_block_list.resize(2);
			//blocks_in_group_key_list.resize(2);
			//data_codewords_in_group_key_list.resize(2);
	
			encoded_data_bits = this->binary_encoded_data_grouped_padded;  

			blocks_in_group_key_list.push_back("no_of_blocks_in_group_1");
			blocks_in_group_key_list.push_back("no_of_blocks_in_group_2");
			data_codewords_in_group_key_list.push_back("no_of_data_code_words_in_group_1");
			data_codewords_in_group_key_list.push_back("no_of_data_code_words_in_group_2");

			tie(idx) = Rules::createLookUpTableKey(this->version_num, this->ec_level);
			cout<<"Version Key: "<<idx<<endl;
			
			for(string x: blocks_in_group_key_list){
				string tmp_str = "";
				tie(tmp_str) = Rules::fetchLookUpTableData(idx, x);
				//cout<<"1: "<<x<<" - "<<tmp_str<<endl;
				int tmp_num = 0;
				if(tmp_str != ""){
					tmp_num = stoi(tmp_str);
				}
				//cout<<"1: "<<tmp_num<<endl;
				no_of_blocks_in_group_list.push_back(tmp_num);
			}
			
			/*
			cout<<"Blocks: "<<endl;
			for(int z: no_of_blocks_in_group_list){
				cout<<z<<endl;
			}
			*/
		
			for(string x: data_codewords_in_group_key_list){
				string tmp_str = "";
				tie(tmp_str) = Rules::fetchLookUpTableData(idx, x);
						 	
				//cout<<"2: "<<x<<" - "<<tmp_str<<endl;
				int tmp_num = 0;
				if(tmp_str != ""){
					tmp_num = stoi(tmp_str);
				}
				no_of_data_codewords_in_block_list.push_back(tmp_num);
			}
		
		

			while(cnt < max_groups){ //No. of groups
				int no_blocks = no_of_blocks_in_group_list[cnt];
				if(no_blocks > 0){

					if(cnt == 0){
						this->is_group_one_filled = true;
						this->no_of_blocks_in_group_one = no_blocks;
					}else{
						this->is_group_two_filled = true;
						this->no_of_blocks_in_group_two = no_blocks;
					}
					int block_cnt = 0;
					int no_data_codewords_for_block = no_of_data_codewords_in_block_list[cnt];
					while(block_cnt < no_blocks){ //No. of block per group
						int per_block_cnt = 0;
						while(per_block_cnt < no_data_codewords_for_block){
							string encoded_binary_string = encoded_data_bits[encoded_cnt];
							//cout<<"En-Cnt: "<<encoded_cnt<<" - "<<encoded_binary_string<<endl;
							if(cnt == 0){
								this->group_one[block_cnt].push_back(encoded_binary_string);
							}else{
								this->group_two[block_cnt].push_back(encoded_binary_string);
							}
							encoded_cnt = encoded_cnt+1;
							per_block_cnt = per_block_cnt+1;
						}
						block_cnt = block_cnt+1;
					}
				}
				cnt = cnt+1;
			}


			/*
			cout<<"Group 1"<<endl;
			for(auto x: this->group_one){
				cout<<"Block "<<x.first<<endl;
				vector<string> block_str;
				block_str = x.second;
				for(auto y: block_str){
					cout<<"Block El: "<<y<<endl;
				}
			}
			cout<<"Group 2"<<endl;
			for(auto x: this->group_two){	
				cout<<"Block "<<x.first<<endl;
				vector<string> block_str;
				block_str = x.second;
				for(auto y: block_str){
					cout<<"Block El: "<<y<<endl;
				}
			}
			*/
		}catch(exception& e){
			cout<<"Error in split: "<<e.what()<<endl;
			//split_encoded_data_in_groups.clear();
		}
		return make_tuple(this->group_one, this->group_two);
	}


	/**
	This function converts the binary string to integer number
	**/
	tuple<int> Rules::convertBinaryToInteger(string binary_string){
		int decimal_num = 0;
		try{
			int len = binary_string.length();
			int cnt = len-1;
			for(char ch: binary_string){
				if(ch == '1'){
					decimal_num += (this->antilogTable[cnt]); 
				}
				cnt = cnt-1;
			}
		}catch(exception& e){
			cout<<"Error in binary to decimal"<<e.what()<<endl;
			decimal_num = 0;
		}
		return make_tuple(decimal_num);
	}

	/**
	This function converts the grouped-block encoded data in
	each 8-bits to decimal
	**/
	tuple<map<int, vector<int>>, map<int, vector<int>>> Rules::convertBlockBinaryToDecimal(){
		try{	
			//cout<<"Group 1"<<endl;
			for(auto x: this->group_one){
				//cout<<"Block "<<x.first<<endl;
				vector<string> block_str;
				block_str = x.second;
				for(auto y: block_str){
					int decimal_num = 0;
					tie(decimal_num) = Rules::convertBinaryToInteger(y);
					this->group_one_decimal[x.first].push_back(decimal_num);
					//cout<<"Block El: "<<y<<endl;
					//cout<<"Block Num: "<<decimal_num<<endl;
				}
			}

			//cout<<"Group 2"<<endl;
			for(auto x: this->group_two){
				//cout<<"Block "<<x.first<<endl;
				vector<string> block_str;
				block_str = x.second;
				for(auto y: block_str){
					int decimal_num = 0;
					tie(decimal_num) = Rules::convertBinaryToInteger(y);
					this->group_two_decimal[x.first].push_back(decimal_num);
					//cout<<"Block El: "<<y<<endl;
					//cout<<"Block Num: "<<decimal_num<<endl;
				}
			}
		}catch(exception& e){
			cout<<"Error in group decimal "<<e.what()<<endl;
		}
		return make_tuple(this->group_one_decimal, this->group_two_decimal);
	}

/*
This function reserves the matrix
*/
tuple<vector<vector<int>>> Rules::qrMatrixReserve(){
	const int rows = this->modules;
	const int cols = rows;
	this->qr_matrix.reserve(rows);
	for(int x=0; x<rows; x++){
		vector<int> tmp_row;
		tmp_row.reserve(cols);
		this->qr_matrix.push_back(tmp_row);
		for(int y=0; y<cols; y++){
			this->qr_matrix[x].push_back(0);
		}
	}
	return make_tuple(this->qr_matrix);
}

/**
This function allocates the finder pattern in the
QR matrix
**/
tuple<vector<vector<int>>> Rules::finderPatternAlignment(){
	try{
		for(int x=0; x<this->qr_matrix.size(); x++){
			vector<int> tmp_s = this->qr_matrix[x];
			for(int y=0; y<tmp_s.size(); y++){
				cout<<tmp_s[y]<<" ";
			}
			cout<<endl;
		}
	}catch(exception& e){

	}
	return make_tuple(this->qr_matrix);
}



/**
 * Step -1
 */
tuple<int> Rules::checkTextType(string message){
    int type = -1;
    tie(type) = Rules::textType(message);
    this->mode_type = type;
    cout<<"Type of Mode: "<<this->mode_type<<endl;
    return make_tuple(type);
}

tuple<vector<string>> Rules::mergeDataAndCCINumAndMode(){
	vector<string> binary_encoded_data_cci_num_mode_bits;
	try{
		vector<string> binary_encoded_data = this->binary_encoded_data;
		string cci_num_bits_padded = this->cci_num_bits_padded;
		string mode_bits = this->mode_bits;
		binary_encoded_data_cci_num_mode_bits.push_back(mode_bits);
		binary_encoded_data_cci_num_mode_bits.push_back(cci_num_bits_padded);
		for(string str_bits: binary_encoded_data){
			binary_encoded_data_cci_num_mode_bits.push_back(str_bits);
		}
		this->printBinaryEncodedData(binary_encoded_data_cci_num_mode_bits);
		this->binary_encoded_data_cci_num_mode_bits = binary_encoded_data_cci_num_mode_bits;
	}catch(exception& e){
	
	}
	return make_tuple(binary_encoded_data_cci_num_mode_bits);
}


/**
 * Step -2
 */
tuple<int> Rules::encodeData(string message, int type){
    int ec_level = -1;
    double ec_level_per = -1;
    tie(ec_level, ec_level_per) = Rules::errorCorrectionLevel(1);
    cout<<"Error Correction Level: "<<this->ec_level<<" "<<ec_level_per<<endl;
    Rules::qrVersion(message, ec_level, ec_level_per);
    cout<<"Version: "<<this->version_num<<endl;
    Rules::qrConvertToBits(message);
    Rules::qrPaddedCharacterCountIndicator(message);
    Rules::mergeDataAndCCINumAndMode();
	Rules::addTerminatorBits();
    Rules::qrGroupDataIn8Bits(); //Divide data in 8 and add 0 to make it multiple of 8
    Rules::qrPaddRemainingBits();
    return make_tuple(type);
}

/**
Step - 3
*/
tuple<int> Rules::generateECCodes(){
	Rules::splitEncodedDataInGroups();
	Polynomial polObj;
	tie(this->logTable, this->antilogTable) = polObj.logAndAntiLog();
	Rules::convertBlockBinaryToDecimal();
	//this->binary_encoded_data_cci_num_mode_bits
	//polObj.convertEncodedBinaryToDecimal(this->binary_encoded_data_cci_num_mode_bits);
	tie(this->group_one_ec_codes, this->group_two_ec_codes) = polObj.generateECCodes(this->ec_codewords, this->group_one_decimal, this->group_two_decimal);
	cout<<"No of Blocks in Group One: "<<this->no_of_blocks_in_group_one<<endl;
	cout<<"No of Blocks in Group two: "<<this->no_of_blocks_in_group_two<<endl;
	return make_tuple(1);
}

/**
Step - 4
**/
tuple<int> Rules::interLeaveDataAndECCodeWords(){
	Polynomial polObj;
	/* This interleaving part we need to implement just created the functions */
	if(this->no_of_blocks_in_group_one > 1 && this->no_of_blocks_in_group_two > 1){
		polObj.interleaveDataCodewords(this->group_one_decimal, this->group_two_decimal);
		polObj.interleaveECCodewords(this->group_one_ec_codes, this->group_two_ec_codes);
	}
	return make_tuple(1);
}

/**
Step - 5
**/
tuple<int> Rules::modulePlacement(){
	Rules::qrMatrixReserve();
	Rules::finderPatternAlignment();
	return make_tuple(1);
}





