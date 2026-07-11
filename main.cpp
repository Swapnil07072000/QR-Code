#include<iostream>
#include<string>
#include<vector>
#include"QRCode.h"
using namespace std;
int main(){
    QRCode qr;
    string message = "123";
    // cout<<"Enter message: ";
    // getline(cin, message);
    qr.getQRCode(message);
    return 0;
}