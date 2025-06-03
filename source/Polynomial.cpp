	#include"Polynomial.h"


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
	tuple<vector<int>, vector<int>> Polynomial::logAndAntiLog(){
		vector<int> log;
		log.resize(this->gf_max_size);
		vector<int> antilog;
		antilog.resize(this->gf_max_size);
		const int start = 0, end = 255;
		try{
			for(int x=start, log_val=1; x<=end; x++){
				if(log_val > 255){
					log_val = log_val^285;
				}
				int exp = x%255;
				log[log_val] = exp;
				antilog[exp] = log_val;
				log_val = log_val << 1;

			}
			this->logTable = log;
			this->antilogTable = antilog;
			//cout<<log.size()<<endl;
			//cout<<"Log Table: "<<endl;
			//Polynomial::printGFTable(log);
			//cout<<"Anti-Log Table: "<<endl;
			//Polynomial::printGFTable(antilog);
		}catch(exception& e){
			log.clear();
			antilog.clear();
		}
		return make_tuple(log, antilog);
	}

	/**
	This function prints the logs values list
	**/
	int Polynomial::printGFTable(vector<int> logantilogTable){
		const int cnt = logantilogTable.size();
		cout<<"Size: "<<cnt<<endl;
		for(int x=0; x<cnt; x++){
			cout<<x<<" "<<logantilogTable[x]<<endl;
		}
		return 0;
	}

	/**
	This function will multiply two exponent numbers which will
	first convert the number in their coefficients and if the 
	number is greater than 255 then we will make it fit in 
	GF range
	we first convert the exponenet to number then again when
	returning we send the exponent term
	**/
	int Polynomial::expMultiply(int first_exp, int second_exp){
		int first_exp_num = 0, second_exp_num = 0;
		int exp_sum = 0; 
		int exp_sum_num = 0;
		try{
			if(first_exp != 0 && second_exp != 0){
				first_exp_num = this->logTable[first_exp];
				second_exp_num = this->logTable[second_exp];
				exp_sum = (first_exp_num+second_exp_num)%255;
				//cout<<"---------------"<<endl;
				//cout<<"OG Exp: "<<first_exp<<" "<<second_exp<<endl;
				//cout<<"Exp: "<<first_exp_num<<" "<<second_exp_num<<endl;
				//cout<<"Exp Sum: "<<exp_sum<<endl;
				exp_sum_num = this->antilogTable[exp_sum];
				//cout<<"EE: "<<exp_sum_num<<endl;
			}else{
				exp_sum_num = 0;
			}
		}catch(exception& e){
			cout<<"Mul Error: "<<e.what()<<endl;
		}		
		return exp_sum_num;
	}


	/**
	This function multiplies two polynomial vector's which is
	according to the GF field multiplication

	**/
	tuple<vector<int>> Polynomial::polyMultiply(vector<int> first_poly, vector<int> second_poly){
		vector<int> final_poly; 
		try{
			const int first_poly_size = first_poly.size();
			const int second_poly_size = second_poly.size();
			const int sum_size = (first_poly_size+second_poly_size)-1;
			//cout<<"Entered the GF mul function"<<endl;
			//final_poly.resize(sum_size);
			for(int x=0; x<sum_size; x++){
				long long int coeff = 0;
				//cout<<"-------"<<x<<"------"<<endl;
				for(int y=0; y<=x; y++){
					int z = x-y;
					//cout<<"Before Coeff: "<<coeff<<endl;
					//cout<<x<<" - "<<y<<" - "<<z<<endl;
					//cout<<"First: "<<first_poly[y]<<" Second: "<<second_poly[z]<<endl;
					int p = (y<first_poly_size?first_poly[y]:0);
					int q = (z<second_poly_size?second_poly[z]:0);
					//coeff = (coeff^(Polynomial::expMultiply(first_poly[y], second_poly[z])));
				
					coeff = (coeff^(Polynomial::expMultiply(p, q)));
					//cout<<"After Coeff: "<<coeff<<endl;
				}
				//cout<<"----End----"<<endl;
				final_poly.push_back(coeff);
			}
		}catch(exception& e){
			cout<<e.what()<<endl;
			final_poly.clear();
		}
		return make_tuple(final_poly);
	}

	/**
	This function calculates the error correction codes(EC)
	degree i.e Error Codes
	**/
	tuple<vector<int>> Polynomial::generateECCodes(int degree){
		vector<int> ec_codes_list;
		//degree = 16;
		try{
			vector<int> final_poly;
			final_poly.push_back(1);
			for(int k=0; k<degree; k++){
				vector<int> tmp_poly;
				tmp_poly.push_back(1);
				tmp_poly.push_back(this->antilogTable[k]);
				//cout<<"--Start---"<<endl;
				//Polynomial::printGFTable(tmp_poly);
				
				//break;
				tie(final_poly) = Polynomial::polyMultiply(final_poly,tmp_poly);
				//Polynomial::printGFTable(final_poly);
				//break;
				//cout<<"---End---"<<endl;
				tmp_poly.clear();
			}
		cout<<"Final Poly Size: "<<final_poly.size()<<endl;
		Polynomial::printGFTable(final_poly);
		}catch(exception& e){
			ec_codes_list.clear();
		}
		return make_tuple(ec_codes_list);
	}



	/**
	This function will convert the encoded binary data to decimal
	numbers
	**/
	tuple<vector<int>> Polynomial::convertEncodedBinaryToDecimal(vector<string> split_binary_encoded_in_groups){
		vector<int> encoded_decimal_data;
		try{
			/*
			for(string binary_num_str: binary_encoded_data){

			}
			*/
		}catch(exception& e){


		}
		return make_tuple(encoded_decimal_data);
	}

