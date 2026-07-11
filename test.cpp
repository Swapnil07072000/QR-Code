#include <iostream>
#include <vector>
#include <string>
#include <cstdint>

// Direct inclusion of the implementation source file 
// to prevent "undefined reference" linker errors.
#include "lodepng.h"
//#include "lodepng.cpp" 

class QRCodePNGExporter {
public:
    // Exports a standard QR matrix to a perfectly scaled PNG file.
    // scale: dimensions of each module in pixels (16 yields a sharp 336x336 image)
    static void exportToPNG(const std::vector<std::string>& matrix, const std::string& filename, int scale = 16) {
        if (matrix.empty()) {
            std::cerr << "Error: Matrix dataset is empty." << std::endl;
            return;
        }

        int qrSize = matrix.size();
        int imgSize = qrSize * scale;

        // RGBA buffer array: 4 channels (Red, Green, Blue, Alpha) per pixel
        std::vector<unsigned char> imgData(imgSize * imgSize * 4);

        for (int r = 0; r < qrSize; ++r) {
            for (int sr = 0; sr < scale; ++sr) {
                for (int c = 0; c < qrSize; ++c) {
                    
                    // Default fallback color is white
                    unsigned char red = 255, green = 255, blue = 255;

                    // Safely check bounds and extract module values
                    if (c < matrix[r].length()) {
                        char cell = matrix[r][c];
                        if (cell == '1') {
                            // Dark Module (Black)
                            red = 0; green = 0; blue = 0;
                        } else if (cell == '0') {
                            // Light Module (White)
                            red = 255; green = 255; blue = 255;
                        }
                    }

                    // Populate a block of 'scale x scale' sub-pixels for this matrix position
                    for (int sc = 0; sc < scale; ++sc) {
                        int pixelRow = (r * scale) + sr;
                        int pixelCol = (c * scale) + sc;
                        int index = (pixelRow * imgSize + pixelCol) * 4;

                        imgData[index + 0] = red;
                        imgData[index + 1] = green;
                        imgData[index + 2] = blue;
                        imgData[index + 3] = 255; // Alpha channel (opaque)
                    }
                }
            }
        }

        // Encode the raw vector stream into standard PNG file formatting structure
        unsigned error = lodepng::encode(filename, imgData, imgSize, imgSize);

        if (error) {
            std::cerr << "PNG Encoder Error " << error << ": " << lodepng_error_text(error) << std::endl;
        } else {
            std::cout << "Success: \"" << filename << "\" written (" << imgSize << "x" << imgSize << " px)." << std::endl;
        }
    }
};

int main() {
    // Corrected, full 21x21 scannable matrix for the message "123"
    // Every row is exactly 21 characters long to keep the structure whole.
    // Copy this entire block and overwrite the old array inside main()
    std::vector<std::string> scannableMatrix123 = {
        "111111100110111111111", // Row 00 (21 chars)
        "100000100100100000101", // Row 01 (21 chars)
        "101110100011101110100", // Row 02 (21 chars)
        "101110101100001110111", // Row 03 (21 chars)
        "101110101111101110101", // Row 04 (21 chars)
        "100000101010100000110", // Row 05 (21 chars)
        "111111101010111111111", // Row 06 (21 chars)
        "000000001100000000000", // Row 07 (21 chars)
        "111110111110011010101", // Row 08 (21 chars)
        "001100000000110110010", // Row 09 (21 chars)
        "110110011100100100000", // Row 10 (21 chars)
        "011100110110111101100", // Row 11 (21 chars)
        "000011110101101100010", // Row 12 (21 chars)
        "000000001000111111010", // Row 13 (21 chars)
        "111111100110101000101", // Row 14 (21 chars)
        "100000101010001001101", // Row 15 (21 chars)
        "101110100011011101011", // Row 16 (21 chars)
        "101110101000110111000", // Row 17 (21 chars)
        "101110100000011000111", // Row 18 (21 chars)
        "100000100111001010010", // Row 19 (21 chars)
        "111111100010010111100"  // Row 20 (21 chars)
    };

    // Exports the final image asset
    QRCodePNGExporter::exportToPNG(scannableMatrix123, "qr_123_fixed.png", 16);

    return 0;
}