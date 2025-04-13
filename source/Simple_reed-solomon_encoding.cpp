/**
 * Reed-Solomon Forward Error correction
 * 1. It works in finite spaces or Galio space : GF(256)
 * 
 * 
 * 
 * 
 * Error correction Levels
 * 1. Level L (Low) 		7% of data bytes can be restored.
 * 2. Level M (Medium) 		15% of data bytes can be restored. 
 * 3. Level Q (Quartile) 	25% of data bytes can be restored.
 * 4. Level H (High) 		30% of data bytes can be restored. 
 * 
 * 
 * 
 * 
 * 
 */
#include<iostream>
#include<vector>
#include<string>
#include<math.h>
#include<tuple>

using namespace std;

class QRCode{
	
	private:
	vector<vector<int>> getMessageSegements(string message, int message_word_len, int ERR_CR_LEVEL){
		vector<vector<int>> message_word;
		int ptr = 0;
		const int message_len = message.length();
		
		while(true){
			int cnt = 0;
			vector<int> tmp_message_word;
			for(int x=ptr; x<message_len; x++){
				int ascii_val = (message[x]+0);
				if(cnt >= message_word_len){
					break;
				}
				tmp_message_word.push_back(ascii_val);
				ptr++;
				cnt++;
			}
			if(cnt < message_word_len){
				while(cnt < message_word_len){
					//Push empty spaces
					tmp_message_word.push_back(0);
					cnt++;
				}
				
			}
			message_word.push_back(tmp_message_word);
			if(ptr >= message_len){
				break;
			}
		}
		 
		return message_word;
	}
	
	tuple<vector<vector<int>>, vector<int>> performPolynomialCalculation(vector<int> x, vector<int> pts_of_evaulation){
		const int len = x.size();
		vector<vector<int>> result{0};
		vector<int> code_word;
		for(auto y: pts_of_evaulation){
			int sum = 0;
			for(int k=0; k<len; k++){
				if(k == 0){
					sum += x[k];
				}else{
					sum += (x[k]*pow(y, k));
				}
			}
			result.push_back({y, sum});
			code_word.push_back(sum);
		}
		return make_tuple(result,code_word);
	}

	tuple<vector<vector<vector<int>>>, vector<vector<int>>> getTheEvaluatedPolynomial(vector<vector<int>> message_word, int message_word_len ,int ERR_CR_LEVEL){
		int error_cr_nums = 0;
		switch(ERR_CR_LEVEL){
			case 2: //MEDIUM
				error_cr_nums = 15;
			break;
			case 3: //QUARTILE
				error_cr_nums = 25;
			break;
			case 4: //HIGH
				error_cr_nums = 30;
			break;
			case 1: //LOW
			default:
				error_cr_nums = 7;
			break;
		}
		const int max_error_num = (((error_cr_nums*(message_word_len*8))/100)/8);
		// cout<<"Max: "<<max_error_num<<endl;
		vector<vector<vector<int>>> calculated_poly{0};
		vector<vector<int>> code_word;
		int parity_total = (2*max_error_num);
		int negative_counter = 0, positive_counter = 0;
		const int tmp_len = message_word_len+parity_total;
		if(tmp_len%2 == 0){ //Even
			for(auto x: message_word){
				vector<int> tmp_pt_list;
				int cnt = (tmp_len/2);
				while(cnt != 0){
					tmp_pt_list.push_back(--negative_counter);
					tmp_pt_list.push_back(++positive_counter);
					cnt--;
				}
				vector<vector<int>> poly{0};
				vector<int> tmp_code_word{0};
				tie(poly, tmp_code_word) = this->performPolynomialCalculation(x, tmp_pt_list);
				calculated_poly.push_back(poly);
				code_word.push_back(tmp_code_word);
			}
		}else{ //Odd
			//
		}
		return make_tuple(calculated_poly, code_word);
	}

	/**
	 * Algorithm:-
	 * 1. Message is divided in message word.
	 * 2. Each message word in then converted to ASCII values m.
	 * 3. They are represented in polynomial form with degree n.
	 * 4. Evaluated them at m+(2t) different points. 2t is for error correction or parity. 
	 * 5. From the (x,y) form the code word (y1, y2, y3, ..., yn).
	 * 
	 * 
	**/
	public:
	void encode(string message, int ERR_CR_LEVEL){
		//
		const int message_word_len = 4;
		vector<vector<int>> message_word; 
		vector<vector<vector<int>>> evaluated_polynomial;
		vector<vector<int>> code_word{0};
		message_word = this->getMessageSegements(message, message_word_len, ERR_CR_LEVEL);
		tie(evaluated_polynomial, code_word) = this->getTheEvaluatedPolynomial(message_word, message_word_len, ERR_CR_LEVEL);
		// cout<<"A";
		int txt = 0;
		for(auto x: message_word){
			cout<<txt<<endl;
			for(auto y: x){
				cout<<y<<"\t";
			}
			txt++;
			cout<<endl;
		}
		cout<<"Evaluated Poly: "<<endl;
		txt = 0;
		for(auto x: evaluated_polynomial){
			cout<<txt<<endl;
			int cnt = 0;
			for(auto y: x){
				cout<<"Poly: "<<cnt<<endl;
				for(auto k: y){
					cout<<k<<"\t";
				}
				cnt++;
				cout<<endl;
			}
			txt++;
			cout<<endl;
		}	
		cout<<"Code Word: "<<endl;
		txt = 0;
		for(auto k: code_word){
			cout<<txt<<" "<<k.size()<<endl;
			for(auto p: k){
				cout<<p<<"\t";
			}
			cout<<endl;
		}
		
		return;
	}
};

int main(){
	string message = "";
	cout<<"Enter the message: ";
	getline(cin, message);
	QRCode qr;
	qr.encode(message, 4);
	cout<<message;
	cout<<endl;
	return 0;
}
