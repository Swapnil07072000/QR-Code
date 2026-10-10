#include <iostream>
#include <string>
#include <vector>
#include "QRCode.h"

using namespace std;

int main(int argc, char* argv[]) {
    QRCode qr;
    string message;

    if (argc > 1) {
        message = argv[1];
    } else {
        cout << "Enter message for QR code: ";
        getline(cin, message);
    }

    if (message.empty()) {
        message = "https://github.com";
    }

    qr.getQRCode(message, ECLevel::ERROR_CORRECT_LEVEL_M);

    return 0;
}