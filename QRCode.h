#ifndef QRCODE_HPP
#define QRCODE_HPP
#include<iostream>
#include<string>
#include<vector>
#include<map>
#include<bitset>
#include<tuple>
#include<queue>
#include<utility>
#include<array>
#include<cstdlib>
#include<algorithm>
#include<fstream>
using namespace std;
enum class ECLevel{ ERROR_CORRECT_LEVEL_L,ERROR_CORRECT_LEVEL_M,ERROR_CORRECT_LEVEL_Q,ERROR_CORRECT_LEVEL_H};
enum class QrMode { NUMERIC, ALPHANUMERIC, BYTE, KANJI };
enum ModuleStatus {EMPTY, RESERVED, DATA};
struct Module {
    int value = 0;
    ModuleStatus status = EMPTY;
};
class QRCode{
    private:
        ECLevel getECLevel(string message, ECLevel ecLevel=ECLevel::ERROR_CORRECT_LEVEL_L);
        QrMode getMode(string message);
        int getSmallestVersion(string message, QrMode mode, ECLevel ecLevel=ECLevel::ERROR_CORRECT_LEVEL_L);
        string getModeIndicator(QrMode mode);
        int getCharacterCountBits(int version, QrMode mode);
        string getCharacterCountIndicator(int version, QrMode mode, string message);
        string encode(string message, QrMode mode);
        string addBits(string modeIndicator, string characterCountIndicator, string encodedBitStream);
        int getRequiredBits(int version, ECLevel ecLevel);
        string addTerminatorBits(string bitStream, int bitSize);
        string makeBiStreamMultipleOfEight(string bitStream);
        string padBitStream(string bitStream, int bitSize);

        array<int,256> LOG;
        array<int,512> EXP;
        vector<string> divideBitStreamInEightBits(string bitStream);
        tuple<int,int,int,int,int> getGroupAndBlockBits(int version, ECLevel ecLevel);
        tuple<int, vector<vector<string>>,vector<vector<string>>> groupBitStreamByBlock(int version, ECLevel ecLevel, vector<string> eightBitStreamList);
        vector<int> generateGeneratorCodeWords(int ecCodeWord);
        vector<int> generateMessageCodeWords(vector<string> blockBitStream);
        vector<int> generateErrorCodeWords(vector<int> messageCodeWord, vector<int> generatorCodeWord);

        vector<int> interleaveBlockMessageCodeWord(int version, ECLevel ecLevel, vector<vector<int>> groupOneMessageCodeWord,vector<vector<int>> groupTwoMessageCodeWord);
        vector<int> interleaveBlockErrorCodeWord(int version, ECLevel ecLevel, vector<vector<int>> groupOneErrorCodeWord, vector<vector<int>> groupTwoErrorCodeWord);
        vector<int> mergeMessageAndErrorCodeWords(vector<int> interleavedMessageCodeWord, vector<int> interleavedErrorCodeWord);
        string convertMergedCodeWordToBitStream(vector<int> mergedCodeWord);
        string addRemainderBits(int version, ECLevel ecLevel, string mergedBitStream);

        int getBestMask(int version, QrMode mode, ECLevel ecLevel, string bitStream);
        vector<vector<Module>> setMatrix(int version, QrMode mode, ECLevel ecLevel, vector<vector<Module>> matrix);
        vector<vector<Module>> setFinderPattern(int version, QrMode mode, ECLevel ecLevel, vector<vector<Module>> matrix);
        vector<vector<Module>> setSeparatorLines(int version, QrMode mode, ECLevel ecLevel, vector<vector<Module>> matrix);
        vector<vector<Module>> setTimingLines(int version, QrMode mode, ECLevel ecLevel, vector<vector<Module>> matrix);
        vector<vector<Module>> setDarkModule(int version, QrMode mode, ECLevel ecLevel, vector<vector<Module>> matrix);
        vector<vector<Module>> reserveFormatInfo(int version, QrMode mode, ECLevel ecLevel, vector<vector<Module>> matrix);
        vector<vector<Module>> reserveVersionInfo(int version, QrMode mode, ECLevel ecLevel, vector<vector<Module>> matrix);
        vector<vector<Module>> setAlignmentPattern(int version, QrMode mode, ECLevel ecLevel, vector<vector<Module>> matrix);
        vector<vector<Module>> setBitStream(int version, QrMode mode, ECLevel ecLevel, string bitStream, vector<vector<Module>> matrix);
        vector<vector<Module>> applyMask(int version, QrMode mode, ECLevel ecLevel, vector<vector<Module>> matrix, int maskPattern);
        string generateFormatBits(ECLevel ecLevel, int maskNum);
        vector<vector<Module>> writeFormatInfo(int version, string formatBits, vector<vector<Module>> matrix);
        string generateVersionBits(int version);
        vector<vector<Module>> writeVersionInfo(int version, string versionBits, vector<vector<Module>> matrix);


        /** Mode */
        bool isNumeric(string message);
        string numericModeEncoding(string message);
        /** String-to-Bit */
        string getBitStream(int bitSize, int number);
        /** Bit-to-Integer */
        int getIntegerOfBitStream(int bitSize, string bitStream);
        /** Block grouping */
        vector<vector<string>> allocateBlockBits(int numOfBlock, int codeWordsPerBlock, queue<string> eightBitStream);
        /** Block Code Word */
        tuple<vector<vector<int>>, vector<vector<int>>> allocateBlockCodeWord(vector<int> generatorCodeWord, vector<vector<string>> groupBitStream);
        /** Log and Antilog */
        tuple<array<int, 256>,array<int, 512>> generateLogAntiLog();
        /** Galois multiply */
        inline int gfMul(int a, int b);
        /** Vector-Vector to Queue-Queue */
        vector<queue<int>> generateMultiDimensionQueue(vector<vector<int>> blockCodeWord);
        /** Reminder Bits after final message */
        int getFinalMessageReminderBits(int version);
        /** Allocate Data Pattern*/
        vector<vector<Module>> setMatrixPattern(int version, int rowStart, int colStart, vector<vector<int>> pattern, vector<vector<Module>> matrix);
        /** Print matrix */
        void printMatrix(int version, vector<vector<Module>> matrix);
        /** Get Modules */
        int getModule(int version);
        /** Penalty */
        int calculatePenalty(int version, vector<vector<Module>> matrix);
        /** Masking Func Group */
        vector<vector<Module>> maskingFuncGroup(int version, QrMode mode, ECLevel ecLevel, string bitStream, int maskPattern);
        /** PNG */
        
        /** Steps */
        tuple<int, QrMode, ECLevel, string> getEncodedBitStream(string message, ECLevel ecLevel);
        tuple<vector<vector<string>>, vector<vector<string>>, vector<vector<int>>, vector<vector<int>>,vector<vector<int>>,vector<vector<int>>> getErrorCodeWords(int version, QrMode mode, ECLevel ecLevel, string bitStream);
        string structureFinalBitStream(int version, QrMode mode, ECLevel ecLevel, vector<vector<int>> groupOneMessageCodeWord, vector<vector<int>> groupTwoMessageCodeWord,vector<vector<int>> groupOneErrorCodeWord, vector<vector<int>> groupTwoErrorCodeWord);
        vector<vector<Module>> modulePlacement(int version, QrMode mode, ECLevel ecLevel, string bitStream);
    public:
        void getQRCode(string message, ECLevel ecLevel=ECLevel::ERROR_CORRECT_LEVEL_L); 
};
#endif