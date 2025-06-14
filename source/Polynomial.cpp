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
	This function divides two exponent terms in the coefficients
	is number greater than 255 then multiply by 254 and if at end the
	exponent is greater than 255 then modulo-divide by 255
	**/
	int Polynomial::expDivide(int first_exp, int second_exp){
		int first_exp_num = 0, second_exp_num = 0;
		int exp_sum = 0; 
		int exp_sum_num = 0;
		try{
			if(first_exp != 0 && second_exp != 0){
				first_exp_num = this->logTable[first_exp];
				second_exp_num = this->logTable[second_exp];
				exp_sum = (first_exp_num+second_exp_num*254)%255;
				exp_sum_num = this->antilogTable[exp_sum];
			}else{
				exp_sum_num = 0;
			}
		}catch(exception& e){
			cout<<"Div Error: "<<e.what()<<endl;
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
	This function divides two polynomial vector's which is
	according to the GF field division

	**/
	tuple<vector<int>> Polynomial::polyDiv(vector<int> first_poly, vector<int> second_poly){
		vector<int> ec_codes;
		try{
			const int max_size = (first_poly.size()-second_poly.size()+1);
			vector<int> rest = first_poly;
			//cout<<"F size: "<<first_poly.size()<<" S size:  "<<second_poly.size()<<endl;
			//cout<<"Q Max-size: "<<max_size<<endl;
			for(int x = 0; x<max_size; x++){
				int elem = rest[0];
				int k = 0;
				const int rest_size = rest.size();
				vector<int> temp;
				if(elem != 0){
					int factor = Polynomial::expDivide(elem, second_poly[0]);
					vector<int> temp_factor;
					vector<int> tmp_subr(rest_size);
					//tmp_subr.reserve(rest_size);
					vector<int> tmp_res;
					temp_factor.push_back(factor);
					tie(tmp_subr) = Polynomial::polyMultiply(second_poly, temp_factor);
					/*
					cout<<" 1: "<<rest_size<<" 2: "<<tmp_subr.size()<<endl;
					cout<<"Factor : "<<factor<<endl;
					for(auto pp: tmp_subr){
						cout<<pp<<endl;
					}
					cout<<" --- Rest --- "<<endl;
					for(auto pp: rest){
						cout<<pp<<endl;
					}
					cout<<" ------------------ "<<endl;
					*/
					//tmp_subr.resize(rest_size);
					int q = rest_size;	
					for(int p=0; p<q; p++){
						int val = rest[p];
						int final_val = 0;
						if(p < tmp_subr.size()){
							final_val = val^tmp_subr[p];
						}else{
							final_val = val^0;
						}
						tmp_res.push_back(final_val);
					}
					rest = tmp_res;
				}
				k = rest_size;
				for(int z=1; z<k; z++){
					temp.push_back(rest[z]);
				}
				rest = temp;
			}
			/*
			cout<<"----"<<endl;
			for(auto k: rest){
				cout<<k<<endl;
			}
			*/
			ec_codes = rest;
		}catch(exception& e){
			cout<<"Vector GF Division Error"<<endl;
		}
		return make_tuple(ec_codes);
	}

	/**
	This function calculates the error correction codes(EC)
	degree i.e Error Codes
	**/
	tuple<map<int, vector<int>>,map<int, vector<int>>> Polynomial::generateECCodes(int degree, map<int, vector<int>> group_one_decimal, map<int, vector<int>> group_two_decimal){
		vector<int> ec_codes_list;
		//degree = 16;
		map<int, vector<int>> group_one_ec_codes;
		map<int, vector<int>> group_two_ec_codes;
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
			//cout<<"Group 1 EC Codes: "<<endl;
			for(auto k: group_one_decimal){
				//cout<<"--->"<<k.first<<endl;
				vector<int> grp_val = k.second;
				vector<int> grp_ec_codes;
				/*
				for(int z: grp_val){
					cout<<z<<endl;
				}
				*/
				tie(grp_ec_codes) = Polynomial::polyDiv(grp_val, final_poly);
				group_one_ec_codes[k.first] = grp_ec_codes;
			}
			//cout<<"Group 2 EC Codes: "<<endl;
			for(auto k: group_two_decimal){
				//cout<<"--->"<<k.first<<endl;
				vector<int> grp_val = k.second;
				vector<int> grp_ec_codes;
				/*
				for(int z: grp_val){
					cout<<z<<endl;
				}
				*/
				tie(grp_ec_codes) = Polynomial::polyDiv(grp_val, final_poly);
				group_two_ec_codes[k.first] = grp_ec_codes;
			}

			
			cout<<"Print Group 1 EC Codes: "<<endl;
			for(auto l: group_one_ec_codes){
				cout<<"Block: "<<l.first<<endl;
				for(auto l2: l.second){
					cout<<l2<<endl;
				}
			}
			cout<<"Print Group 2 EC Codes: "<<endl;
			for(auto l: group_two_ec_codes){
				cout<<"Block: "<<l.first<<endl;
				for(auto l2: l.second){
					cout<<l2<<endl;
				}
			}

		}catch(exception& e){
			ec_codes_list.clear();
		}
		return make_tuple(group_one_ec_codes, group_two_ec_codes);
	}

	/**
	This function will interleave the blocks code words like,
	block 1: 1 3
	block 2: 2 4
	block 3: 5 6
	block 4: 7 8
	then,
	interleave list: 1, 2, 5, 7, 3, 4, 6, 8
	**/
	tuple<vector<int>> Polynomial::interleaveDataCodewords(map<int, vector<int>> group_one_decimal, map<int, vector<int>> group_two_decimal){
		vector<int> interleave_codewords;
		try{

		}catch(exception& e){

		}
		return make_tuple(interleave_codewords);
	}
	

	/**
	This function will interleave the blocks error code words like,
	block 1: 1 3
	block 2: 2 4
	block 3: 5 6
	block 4: 7 8
	then,
	interleave list: 1, 2, 5, 7, 3, 4, 6, 8
	**/
	tuple<vector<int>> Polynomial::interleaveECCodewords(map<int, vector<int>> group_one_ec_codes, map<int, vector<int>> group_two_ec_codes){	
		vector<int> interleave_eccodewords;
		try{

		}catch(exception& e){

		}
		return make_tuple(interleave_eccodewords);
	}




