#include<iostream>
#include<vector>
#include<string>
#include<math.h>
#include<tuple>

using namespace std;

class DataAnalyze{
	private:
		vector<string> analyzeData(string data){
			cout<<data<<endl;
			return {};
		}
	public:
		vector<string> getData(string data){
			cout<<data<<endl;
			return {};
		}	
};

int main(){
	DataAnalyze aobj;
	string message = "";
	cout<<"Enter the message: ";
	cin>>message;
	aobj.getData(message);
	return 0;
}
