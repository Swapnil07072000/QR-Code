#include<iostream>
#include<string>
#include<tuple>
#include"Rules.h"

using namespace std;

class QR{
    private:
        string qr_text = "";
    public: 
        /**
         * Get & Set Message
         */
        string getQRMessage(){
            return this->qr_text;
        }
        int setQRMessage(string qr_text){
            this->qr_text =  qr_text;
            return 0;
        }
        /**
         * QR Code
         */
        void QRCode(){
            try{
                Rules r;
                int type = -1;
                tie(type) = r.checkTextType(this->qr_text);
                r.encodeData(this->qr_text, type);
				r.generateECCodes();
				r.interLeaveDataAndECCodeWords();
				r.modulePlacement();
            }catch(exception& e){
                std::cerr << e.what() << '\n';
            }
            
        }
};


int main(){
    QR qr;
    string text = "", type = "";
    cout<<"Enter the message: ";
    getline(cin,text);
    qr.setQRMessage(text);
    qr.QRCode();
    return 0;
}
