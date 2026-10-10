#include"QRCode.h"
#include"lodepng.h"
#include<cstdint>

struct CapacityRow {
    int version;
    ECLevel ec;
    int maxNumeric;
    int maxAlpha;
    int maxByte;
    int maxKanji;
};
struct EcRow {
    int version;
    ECLevel ec;
    int totalDataCodewords;
    int ecCodewordsPerBlock;
    int group1Blocks;
    int group1DataCodewordsPerBlock;
    int group2Blocks;
    int group2DataCodewordsPerBlock;
};
struct QrReminderBits {
    int version;
    int remainderBits;
};
const CapacityRow CAPACITY_TABLE[] = {
    {1, ECLevel::ERROR_CORRECT_LEVEL_L, 41, 25, 17, 10},   {1, ECLevel::ERROR_CORRECT_LEVEL_M, 34, 20, 14, 8},   {1, ECLevel::ERROR_CORRECT_LEVEL_Q, 27, 16, 11, 7},   {1, ECLevel::ERROR_CORRECT_LEVEL_H, 17, 10, 7, 4},
    {2, ECLevel::ERROR_CORRECT_LEVEL_L, 77, 47, 32, 20},   {2, ECLevel::ERROR_CORRECT_LEVEL_M, 63, 38, 26, 16},  {2, ECLevel::ERROR_CORRECT_LEVEL_Q, 48, 29, 20, 12},  {2, ECLevel::ERROR_CORRECT_LEVEL_H, 34, 20, 14, 8},
    {3, ECLevel::ERROR_CORRECT_LEVEL_L, 127, 77, 53, 32},  {3, ECLevel::ERROR_CORRECT_LEVEL_M, 101, 61, 42, 26}, {3, ECLevel::ERROR_CORRECT_LEVEL_Q, 77, 47, 32, 20},  {3, ECLevel::ERROR_CORRECT_LEVEL_H, 58, 35, 24, 15},
    {4, ECLevel::ERROR_CORRECT_LEVEL_L, 187, 114, 78, 48}, {4, ECLevel::ERROR_CORRECT_LEVEL_M, 149, 90, 62, 38}, {4, ECLevel::ERROR_CORRECT_LEVEL_Q, 111, 67, 46, 28}, {4, ECLevel::ERROR_CORRECT_LEVEL_H, 82, 50, 34, 21},
    {5, ECLevel::ERROR_CORRECT_LEVEL_L, 255, 154, 106, 65},{5, ECLevel::ERROR_CORRECT_LEVEL_M, 202, 122, 84, 52},{5, ECLevel::ERROR_CORRECT_LEVEL_Q, 144, 87, 60, 37},{5, ECLevel::ERROR_CORRECT_LEVEL_H, 106, 64, 44, 27},
    {6, ECLevel::ERROR_CORRECT_LEVEL_L, 322, 195, 134, 82},{6, ECLevel::ERROR_CORRECT_LEVEL_M, 255, 154, 106, 65},{6, ECLevel::ERROR_CORRECT_LEVEL_Q, 178, 108, 74, 45},{6, ECLevel::ERROR_CORRECT_LEVEL_H, 139, 84, 58, 36},
    {7, ECLevel::ERROR_CORRECT_LEVEL_L, 370, 224, 154, 95},{7, ECLevel::ERROR_CORRECT_LEVEL_M, 293, 178, 122, 75},{7, ECLevel::ERROR_CORRECT_LEVEL_Q, 207, 125, 86, 53},{7, ECLevel::ERROR_CORRECT_LEVEL_H, 154, 93, 64, 39},
    {8, ECLevel::ERROR_CORRECT_LEVEL_L, 461, 279, 192, 118},{8, ECLevel::ERROR_CORRECT_LEVEL_M, 365, 221, 152, 93},{8, ECLevel::ERROR_CORRECT_LEVEL_Q, 259, 157, 108, 66},{8, ECLevel::ERROR_CORRECT_LEVEL_H, 202, 122, 84, 52},
    {9, ECLevel::ERROR_CORRECT_LEVEL_L, 552, 335, 230, 141},{9, ECLevel::ERROR_CORRECT_LEVEL_M, 432, 262, 180, 111},{9, ECLevel::ERROR_CORRECT_LEVEL_Q, 312, 189, 130, 80},{9, ECLevel::ERROR_CORRECT_LEVEL_H, 235, 143, 98, 60},
    {10, ECLevel::ERROR_CORRECT_LEVEL_L, 652, 395, 271, 166},{10, ECLevel::ERROR_CORRECT_LEVEL_M, 513, 311, 213, 131},{10, ECLevel::ERROR_CORRECT_LEVEL_Q, 364, 221, 151, 93},{10, ECLevel::ERROR_CORRECT_LEVEL_H, 288, 174, 119, 73},
    {11, ECLevel::ERROR_CORRECT_LEVEL_L, 772, 468, 321, 197},{11, ECLevel::ERROR_CORRECT_LEVEL_M, 604, 366, 251, 154},{11, ECLevel::ERROR_CORRECT_LEVEL_Q, 427, 259, 177, 109},{11, ECLevel::ERROR_CORRECT_LEVEL_H, 331, 200, 137, 84},
    {12, ECLevel::ERROR_CORRECT_LEVEL_L, 883, 535, 367, 225},{12, ECLevel::ERROR_CORRECT_LEVEL_M, 691, 419, 287, 176},{12, ECLevel::ERROR_CORRECT_LEVEL_Q, 489, 296, 203, 125},{12, ECLevel::ERROR_CORRECT_LEVEL_H, 374, 227, 155, 95},
    {13, ECLevel::ERROR_CORRECT_LEVEL_L, 1022, 619, 425, 261},{13, ECLevel::ERROR_CORRECT_LEVEL_M, 796, 483, 331, 203},{13, ECLevel::ERROR_CORRECT_LEVEL_Q, 580, 352, 241, 148},{13, ECLevel::ERROR_CORRECT_LEVEL_H, 427, 259, 177, 109},
    {14, ECLevel::ERROR_CORRECT_LEVEL_L, 1101, 667, 458, 281},{14, ECLevel::ERROR_CORRECT_LEVEL_M, 871, 528, 362, 222},{14, ECLevel::ERROR_CORRECT_LEVEL_Q, 621, 376, 258, 158},{14, ECLevel::ERROR_CORRECT_LEVEL_H, 468, 283, 194, 119},
    {15, ECLevel::ERROR_CORRECT_LEVEL_L, 1250, 758, 520, 319},{15, ECLevel::ERROR_CORRECT_LEVEL_M, 991, 600, 412, 253},{15, ECLevel::ERROR_CORRECT_LEVEL_Q, 703, 426, 292, 179},{15, ECLevel::ERROR_CORRECT_LEVEL_H, 530, 321, 220, 135},
    {16, ECLevel::ERROR_CORRECT_LEVEL_L, 1408, 854, 586, 359},{16, ECLevel::ERROR_CORRECT_LEVEL_M, 1082, 656, 450, 276},{16, ECLevel::ERROR_CORRECT_LEVEL_Q, 775, 470, 322, 198},{16, ECLevel::ERROR_CORRECT_LEVEL_H, 602, 365, 250, 153},
    {17, ECLevel::ERROR_CORRECT_LEVEL_L, 1548, 938, 644, 395},{17, ECLevel::ERROR_CORRECT_LEVEL_M, 1212, 734, 504, 309},{17, ECLevel::ERROR_CORRECT_LEVEL_Q, 876, 531, 364, 223},{17, ECLevel::ERROR_CORRECT_LEVEL_H, 674, 408, 280, 172},
    {18, ECLevel::ERROR_CORRECT_LEVEL_L, 1725, 1046, 718, 440},{18, ECLevel::ERROR_CORRECT_LEVEL_M, 1346, 816, 560, 343},{18, ECLevel::ERROR_CORRECT_LEVEL_Q, 948, 574, 394, 242},{18, ECLevel::ERROR_CORRECT_LEVEL_H, 746, 452, 310, 190},
    {19, ECLevel::ERROR_CORRECT_LEVEL_L, 1903, 1153, 792, 485},{19, ECLevel::ERROR_CORRECT_LEVEL_M, 1500, 909, 624, 382},{19, ECLevel::ERROR_CORRECT_LEVEL_Q, 1063, 644, 442, 271},{19, ECLevel::ERROR_CORRECT_LEVEL_H, 813, 493, 339, 208},
    {20, ECLevel::ERROR_CORRECT_LEVEL_L, 2061, 1249, 858, 526},{20, ECLevel::ERROR_CORRECT_LEVEL_M, 1600, 970, 666, 408},{20, ECLevel::ERROR_CORRECT_LEVEL_Q, 1159, 702, 482, 295},{20, ECLevel::ERROR_CORRECT_LEVEL_H, 873, 529, 364, 223},
    {21, ECLevel::ERROR_CORRECT_LEVEL_L, 2232, 1352, 929, 569},{21, ECLevel::ERROR_CORRECT_LEVEL_M, 1708, 1035, 711, 436},{21, ECLevel::ERROR_CORRECT_LEVEL_Q, 1224, 742, 509, 312},{21, ECLevel::ERROR_CORRECT_LEVEL_H, 937, 568, 390, 239},
    {22, ECLevel::ERROR_CORRECT_LEVEL_L, 2409, 1460, 1003, 615},{22, ECLevel::ERROR_CORRECT_LEVEL_M, 1872, 1134, 779, 478},{22, ECLevel::ERROR_CORRECT_LEVEL_Q, 1358, 823, 565, 346},{22, ECLevel::ERROR_CORRECT_LEVEL_H, 984, 596, 410, 251},
    {23, ECLevel::ERROR_CORRECT_LEVEL_L, 2620, 1588, 1091, 669},{23, ECLevel::ERROR_CORRECT_LEVEL_M, 2059, 1248, 857, 525},{23, ECLevel::ERROR_CORRECT_LEVEL_Q, 1468, 890, 611, 374},{23, ECLevel::ERROR_CORRECT_LEVEL_H, 1065, 645, 443, 271},
    {24, ECLevel::ERROR_CORRECT_LEVEL_L, 2812, 1704, 1171, 718},{24, ECLevel::ERROR_CORRECT_LEVEL_M, 2188, 1326, 911, 558},{24, ECLevel::ERROR_CORRECT_LEVEL_Q, 1588, 963, 661, 405},{24, ECLevel::ERROR_CORRECT_LEVEL_H, 1145, 694, 477, 292},
    {25, ECLevel::ERROR_CORRECT_LEVEL_L, 3057, 1853, 1273, 780},{25, ECLevel::ERROR_CORRECT_LEVEL_M, 2395, 1451, 997, 611},{25, ECLevel::ERROR_CORRECT_LEVEL_Q, 1718, 1041, 715, 438},{25, ECLevel::ERROR_CORRECT_LEVEL_H, 1222, 741, 509, 312},
    {26, ECLevel::ERROR_CORRECT_LEVEL_L, 3283, 1990, 1367, 838},{26, ECLevel::ERROR_CORRECT_LEVEL_M, 2544, 1542, 1059, 649},{26, ECLevel::ERROR_CORRECT_LEVEL_Q, 1804, 1094, 751, 460},{26, ECLevel::ERROR_CORRECT_LEVEL_H, 1310, 794, 545, 334},
    {27, ECLevel::ERROR_CORRECT_LEVEL_L, 3517, 2022, 1465, 898},{27, ECLevel::ERROR_CORRECT_LEVEL_M, 2701, 1637, 1125, 689},{27, ECLevel::ERROR_CORRECT_LEVEL_Q, 1930, 1170, 803, 492},{27, ECLevel::ERROR_CORRECT_LEVEL_H, 1381, 837, 575, 352},
    {28, ECLevel::ERROR_CORRECT_LEVEL_L, 3669, 2223, 1528, 936},{28, ECLevel::ERROR_CORRECT_LEVEL_M, 2857, 1732, 1190, 729},{28, ECLevel::ERROR_CORRECT_LEVEL_Q, 2012, 1220, 838, 513},{28, ECLevel::ERROR_CORRECT_LEVEL_H, 1468, 890, 611, 374},
    {29, ECLevel::ERROR_CORRECT_LEVEL_L, 3909, 2369, 1628, 997},{29, ECLevel::ERROR_CORRECT_LEVEL_M, 3035, 1839, 1264, 774},{29, ECLevel::ERROR_CORRECT_LEVEL_Q, 2142, 1298, 892, 546},{29, ECLevel::ERROR_CORRECT_LEVEL_H, 1531, 928, 638, 391},
    {30, ECLevel::ERROR_CORRECT_LEVEL_L, 4158, 2520, 1732, 1061},{30, ECLevel::ERROR_CORRECT_LEVEL_M, 3289, 1994, 1370, 839},{30, ECLevel::ERROR_CORRECT_LEVEL_Q, 2323, 1408, 967, 592},{30, ECLevel::ERROR_CORRECT_LEVEL_H, 1626, 986, 677, 415},
    {31, ECLevel::ERROR_CORRECT_LEVEL_L, 4417, 2677, 1840, 1127},{31, ECLevel::ERROR_CORRECT_LEVEL_M, 3486, 2113, 1452, 889},{31, ECLevel::ERROR_CORRECT_LEVEL_Q, 2435, 1476, 1015, 621},{31, ECLevel::ERROR_CORRECT_LEVEL_H, 1722, 1044, 717, 439},
    {32, ECLevel::ERROR_CORRECT_LEVEL_L, 4686, 2840, 1952, 1196},{32, ECLevel::ERROR_CORRECT_LEVEL_M, 3693, 2238, 1538, 942},{32, ECLevel::ERROR_CORRECT_LEVEL_Q, 2592, 1571, 1080, 661},{32, ECLevel::ERROR_CORRECT_LEVEL_H, 1812, 1098, 755, 462},
    {33, ECLevel::ERROR_CORRECT_LEVEL_L, 4965, 3009, 2068, 1267},{33, ECLevel::ERROR_CORRECT_LEVEL_M, 3909, 2369, 1628, 997},{33, ECLevel::ERROR_CORRECT_LEVEL_Q, 2743, 1663, 1143, 700},{33, ECLevel::ERROR_CORRECT_LEVEL_H, 1914, 1160, 797, 488},
    {34, ECLevel::ERROR_CORRECT_LEVEL_L, 5253, 3183, 2188, 1340},{34, ECLevel::ERROR_CORRECT_LEVEL_M, 4134, 2506, 1722, 1055},{34, ECLevel::ERROR_CORRECT_LEVEL_Q, 2907, 1762, 1211, 742},{34, ECLevel::ERROR_CORRECT_LEVEL_H, 1992, 1207, 829, 508},
    {35, ECLevel::ERROR_CORRECT_LEVEL_L, 5529, 3351, 2303, 1411},{35, ECLevel::ERROR_CORRECT_LEVEL_M, 4343, 2532, 1809, 1108},{35, ECLevel::ERROR_CORRECT_LEVEL_Q, 3057, 1853, 1273, 780},{35, ECLevel::ERROR_CORRECT_LEVEL_H, 2108, 1278, 878, 538},
    {36, ECLevel::ERROR_CORRECT_LEVEL_L, 5836, 3537, 2431, 1489},{36, ECLevel::ERROR_CORRECT_LEVEL_M, 4588, 2780, 1911, 1171},{36, ECLevel::ERROR_CORRECT_LEVEL_Q, 3241, 1964, 1350, 827},{36, ECLevel::ERROR_CORRECT_LEVEL_H, 2211, 1340, 921, 564},
    {37, ECLevel::ERROR_CORRECT_LEVEL_L, 6153, 3729, 2563, 1570},{37, ECLevel::ERROR_CORRECT_LEVEL_M, 4775, 2894, 1989, 1218},{37, ECLevel::ERROR_CORRECT_LEVEL_Q, 3417, 2071, 1423, 871},{37, ECLevel::ERROR_CORRECT_LEVEL_H, 2334, 1415, 972, 595},
    {38, ECLevel::ERROR_CORRECT_LEVEL_L, 6479, 3927, 2699, 1653},{38, ECLevel::ERROR_CORRECT_LEVEL_M, 5039, 3054, 2099, 1285},{38, ECLevel::ERROR_CORRECT_LEVEL_Q, 3599, 2181, 1499, 918},{38, ECLevel::ERROR_CORRECT_LEVEL_H, 2453, 1487, 1022, 625},
    {39, ECLevel::ERROR_CORRECT_LEVEL_L, 6743, 4087, 2809, 1720},{39, ECLevel::ERROR_CORRECT_LEVEL_M, 5313, 3220, 2213, 1355},{39, ECLevel::ERROR_CORRECT_LEVEL_Q, 3791, 2298, 1579, 967},{39, ECLevel::ERROR_CORRECT_LEVEL_H, 2566, 1555, 1069, 654},
    {40, ECLevel::ERROR_CORRECT_LEVEL_L, 7089, 4296, 2953, 1808},{40, ECLevel::ERROR_CORRECT_LEVEL_M, 5596, 3391, 2331, 1427},{40, ECLevel::ERROR_CORRECT_LEVEL_Q, 3993, 2420, 1663, 1018},{40, ECLevel::ERROR_CORRECT_LEVEL_H, 2718, 1647, 1131, 692}
};
const EcRow EC_TABLE[] = {
    {1, ECLevel::ERROR_CORRECT_LEVEL_L, 19, 7,  1, 19, 0, 0}, {1, ECLevel::ERROR_CORRECT_LEVEL_M, 16, 10, 1, 16, 0, 0}, {1, ECLevel::ERROR_CORRECT_LEVEL_Q, 13, 13, 1, 13, 0, 0}, {1, ECLevel::ERROR_CORRECT_LEVEL_H, 9,  17, 1, 9,  0, 0},
    {2, ECLevel::ERROR_CORRECT_LEVEL_L, 34, 10, 1, 34, 0, 0}, {2, ECLevel::ERROR_CORRECT_LEVEL_M, 28, 16, 1, 28, 0, 0}, {2, ECLevel::ERROR_CORRECT_LEVEL_Q, 22, 22, 1, 22, 0, 0}, {2, ECLevel::ERROR_CORRECT_LEVEL_H, 16, 28, 1, 16, 0, 0},
    {3, ECLevel::ERROR_CORRECT_LEVEL_L, 55, 15, 1, 55, 0, 0}, {3, ECLevel::ERROR_CORRECT_LEVEL_M, 44, 26, 1, 44, 0, 0}, {3, ECLevel::ERROR_CORRECT_LEVEL_Q, 34, 18, 2, 17, 0, 0}, {3, ECLevel::ERROR_CORRECT_LEVEL_H, 26, 22, 2, 13, 0, 0},
    {4, ECLevel::ERROR_CORRECT_LEVEL_L, 80, 20, 1, 80, 0, 0}, {4, ECLevel::ERROR_CORRECT_LEVEL_M, 64, 18, 2, 32, 0, 0}, {4, ECLevel::ERROR_CORRECT_LEVEL_Q, 48, 26, 2, 24, 0, 0}, {4, ECLevel::ERROR_CORRECT_LEVEL_H, 36, 16, 4, 9,  0, 0},
    {5, ECLevel::ERROR_CORRECT_LEVEL_L, 108, 26, 1, 108, 0, 0},{5, ECLevel::ERROR_CORRECT_LEVEL_M, 86, 24, 2, 43, 0, 0}, {5, ECLevel::ERROR_CORRECT_LEVEL_Q, 62, 18, 2, 15, 2, 16},{5, ECLevel::ERROR_CORRECT_LEVEL_H, 46, 22, 2, 11, 2, 12},
    {6, ECLevel::ERROR_CORRECT_LEVEL_L, 136, 18, 2, 68, 0, 0}, {6, ECLevel::ERROR_CORRECT_LEVEL_M, 108, 16, 4, 27, 0, 0}, {6, ECLevel::ERROR_CORRECT_LEVEL_Q, 76, 24, 4, 19, 0, 0}, {6, ECLevel::ERROR_CORRECT_LEVEL_H, 60, 28, 4, 15, 0, 0},
    {7, ECLevel::ERROR_CORRECT_LEVEL_L, 156, 20, 2, 78, 0, 0}, {7, ECLevel::ERROR_CORRECT_LEVEL_M, 124, 18, 4, 31, 0, 0}, {7, ECLevel::ERROR_CORRECT_LEVEL_Q, 88, 18, 2, 14, 4, 15},{7, ECLevel::ERROR_CORRECT_LEVEL_H, 66, 26, 4, 13, 1, 14},
    {8, ECLevel::ERROR_CORRECT_LEVEL_L, 194, 24, 2, 97, 0, 0}, {8, ECLevel::ERROR_CORRECT_LEVEL_M, 154, 22, 2, 38, 2, 39},{8, ECLevel::ERROR_CORRECT_LEVEL_Q, 110, 22, 4, 18, 2, 19},{8, ECLevel::ERROR_CORRECT_LEVEL_H, 86, 26, 4, 14, 2, 15},
    {9, ECLevel::ERROR_CORRECT_LEVEL_L, 232, 30, 2, 116, 0, 0},{9, ECLevel::ERROR_CORRECT_LEVEL_M, 182, 22, 3, 36, 2, 37},{9, ECLevel::ERROR_CORRECT_LEVEL_Q, 132, 20, 4, 16, 4, 17},{9, ECLevel::ERROR_CORRECT_LEVEL_H, 100, 24, 4, 12, 4, 13},
    {10, ECLevel::ERROR_CORRECT_LEVEL_L, 272, 18, 4, 68, 0, 0},{10, ECLevel::ERROR_CORRECT_LEVEL_M, 216, 26, 4, 43, 1, 44},{10, ECLevel::ERROR_CORRECT_LEVEL_Q, 154, 24, 6, 19, 2, 20},{10, ECLevel::ERROR_CORRECT_LEVEL_H, 122, 28, 6, 15, 2, 16},
    {11, ECLevel::ERROR_CORRECT_LEVEL_L, 324, 20, 4, 81, 0, 0},{11, ECLevel::ERROR_CORRECT_LEVEL_M, 254, 30, 1, 50, 4, 51},{11, ECLevel::ERROR_CORRECT_LEVEL_Q, 180, 28, 4, 22, 4, 23},{11, ECLevel::ERROR_CORRECT_LEVEL_H, 140, 24, 3, 12, 8, 13},
    {12, ECLevel::ERROR_CORRECT_LEVEL_L, 368, 24, 4, 92, 0, 0},{12, ECLevel::ERROR_CORRECT_LEVEL_M, 290, 22, 6, 36, 2, 37},{12, ECLevel::ERROR_CORRECT_LEVEL_Q, 206, 26, 4, 20, 6, 21},{12, ECLevel::ERROR_CORRECT_LEVEL_H, 158, 28, 7, 14, 4, 15},
    {13, ECLevel::ERROR_CORRECT_LEVEL_L, 428, 26, 4, 107, 0, 0},{13, ECLevel::ERROR_CORRECT_LEVEL_M, 334, 22, 8, 37, 1, 38},{13, ECLevel::ERROR_CORRECT_LEVEL_Q, 244, 24, 8, 20, 4, 21},{13, ECLevel::ERROR_CORRECT_LEVEL_H, 180, 22, 12, 11, 4, 12},
    {14, ECLevel::ERROR_CORRECT_LEVEL_L, 460, 30, 4, 115, 0, 0},{14, ECLevel::ERROR_CORRECT_LEVEL_M, 365, 24, 4, 40, 5, 41},{14, ECLevel::ERROR_CORRECT_LEVEL_Q, 261, 20, 11, 16, 5, 17},{14, ECLevel::ERROR_CORRECT_LEVEL_H, 197, 24, 11, 12, 5, 13},
    {15, ECLevel::ERROR_CORRECT_LEVEL_L, 523, 22, 5, 87, 1, 88},{15, ECLevel::ERROR_CORRECT_LEVEL_M, 415, 24, 5, 41, 5, 42},{15, ECLevel::ERROR_CORRECT_LEVEL_Q, 295, 30, 5, 24, 7, 25},{15, ECLevel::ERROR_CORRECT_LEVEL_H, 223, 24, 11, 12, 7, 13},
    {16, ECLevel::ERROR_CORRECT_LEVEL_L, 589, 24, 5, 98, 1, 99},{16, ECLevel::ERROR_CORRECT_LEVEL_M, 453, 28, 7, 45, 3, 46},{16, ECLevel::ERROR_CORRECT_LEVEL_Q, 325, 24, 15, 19, 2, 20},{16, ECLevel::ERROR_CORRECT_LEVEL_H, 253, 30, 3, 15, 13, 16},
    {17, ECLevel::ERROR_CORRECT_LEVEL_L, 647, 28, 1, 119, 5, 120},{17, ECLevel::ERROR_CORRECT_LEVEL_M, 507, 28, 10, 46, 1, 47},{17, ECLevel::ERROR_CORRECT_LEVEL_Q, 367, 28, 1, 22, 15, 23},{17, ECLevel::ERROR_CORRECT_LEVEL_H, 283, 28, 2, 14, 17, 15},
    {18, ECLevel::ERROR_CORRECT_LEVEL_L, 721, 30, 5, 120, 1, 121},{18, ECLevel::ERROR_CORRECT_LEVEL_M, 563, 26, 9, 43, 4, 44},{18, ECLevel::ERROR_CORRECT_LEVEL_Q, 397, 28, 17, 22, 1, 23},{18, ECLevel::ERROR_CORRECT_LEVEL_H, 313, 28, 2, 14, 19, 15},
    {19, ECLevel::ERROR_CORRECT_LEVEL_L, 795, 28, 3, 113, 4, 114},{19, ECLevel::ERROR_CORRECT_LEVEL_M, 627, 26, 3, 44, 11, 45},{19, ECLevel::ERROR_CORRECT_LEVEL_Q, 445, 26, 17, 21, 4, 22},{19, ECLevel::ERROR_CORRECT_LEVEL_H, 341, 26, 9, 13, 16, 14},
    {20, ECLevel::ERROR_CORRECT_LEVEL_L, 861, 28, 3, 107, 5, 108},{20, ECLevel::ERROR_CORRECT_LEVEL_M, 669, 26, 3, 41, 13, 42},{20, ECLevel::ERROR_CORRECT_LEVEL_Q, 485, 30, 15, 24, 5, 25},{20, ECLevel::ERROR_CORRECT_LEVEL_H, 385, 28, 15, 15, 10, 16},
    {21, ECLevel::ERROR_CORRECT_LEVEL_L, 932, 28, 4, 116, 4, 117},{21, ECLevel::ERROR_CORRECT_LEVEL_M, 714, 26, 17, 42, 0, 0},{21, ECLevel::ERROR_CORRECT_LEVEL_Q, 512, 28, 17, 22, 6, 23},{21, ECLevel::ERROR_CORRECT_LEVEL_H, 406, 30, 19, 16, 6, 17},
    {22, ECLevel::ERROR_CORRECT_LEVEL_L, 1006, 28, 2, 111, 7, 112},{22, ECLevel::ERROR_CORRECT_LEVEL_M, 782, 28, 17, 46, 0, 0},{22, ECLevel::ERROR_CORRECT_LEVEL_Q, 568, 30, 7, 24, 16, 25},{22, ECLevel::ERROR_CORRECT_LEVEL_H, 442, 24, 34, 13, 0, 0},
    {23, ECLevel::ERROR_CORRECT_LEVEL_L, 1094, 30, 4, 121, 5, 122},{23, ECLevel::ERROR_CORRECT_LEVEL_M, 860, 28, 4, 47, 14, 48},{23, ECLevel::ERROR_CORRECT_LEVEL_Q, 614, 30, 11, 24, 14, 25},{23, ECLevel::ERROR_CORRECT_LEVEL_H, 464, 30, 16, 15, 14, 16},
    {24, ECLevel::ERROR_CORRECT_LEVEL_L, 1174, 30, 6, 117, 4, 118},{24, ECLevel::ERROR_CORRECT_LEVEL_M, 914, 28, 6, 45, 14, 46},{24, ECLevel::ERROR_CORRECT_LEVEL_Q, 664, 30, 11, 24, 16, 25},{24, ECLevel::ERROR_CORRECT_LEVEL_H, 514, 30, 30, 16, 2, 17},
    {25, ECLevel::ERROR_CORRECT_LEVEL_L, 1276, 26, 8, 106, 4, 107},{25, ECLevel::ERROR_CORRECT_LEVEL_M, 1000, 28, 8, 47, 13, 48},{25, ECLevel::ERROR_CORRECT_LEVEL_Q, 718, 30, 7, 24, 22, 25},{25, ECLevel::ERROR_CORRECT_LEVEL_H, 538, 30, 22, 15, 13, 16},
    {26, ECLevel::ERROR_CORRECT_LEVEL_L, 1370, 28, 10, 114, 2, 115},{26, ECLevel::ERROR_CORRECT_LEVEL_M, 1062, 28, 19, 46, 4, 47},{26, ECLevel::ERROR_CORRECT_LEVEL_Q, 754, 28, 28, 22, 6, 23},{26, ECLevel::ERROR_CORRECT_LEVEL_H, 596, 30, 33, 16, 4, 17},
    {27, ECLevel::ERROR_CORRECT_LEVEL_L, 1468, 30, 8, 122, 4, 123},{27, ECLevel::ERROR_CORRECT_LEVEL_M, 1128, 28, 22, 45, 3, 46},{27, ECLevel::ERROR_CORRECT_LEVEL_Q, 808, 30, 8, 23, 26, 24},{27, ECLevel::ERROR_CORRECT_LEVEL_H, 628, 30, 12, 15, 28, 16},
    {28, ECLevel::ERROR_CORRECT_LEVEL_L, 1531, 30, 3, 117, 10, 118},{28, ECLevel::ERROR_CORRECT_LEVEL_M, 1193, 28, 3, 45, 23, 46},{28, ECLevel::ERROR_CORRECT_LEVEL_Q, 871, 30, 4, 24, 31, 25},{28, ECLevel::ERROR_CORRECT_LEVEL_H, 661, 30, 11, 15, 31, 16},
    {29, ECLevel::ERROR_CORRECT_LEVEL_L, 1631, 30, 7, 116, 7, 117},{29, ECLevel::ERROR_CORRECT_LEVEL_M, 1267, 28, 21, 45, 7, 46},{29, ECLevel::ERROR_CORRECT_LEVEL_Q, 911, 30, 1, 23, 37, 24},{29, ECLevel::ERROR_CORRECT_LEVEL_H, 701, 30, 19, 15, 26, 16},
    {30, ECLevel::ERROR_CORRECT_LEVEL_L, 1735, 30, 5, 115, 10, 116},{30, ECLevel::ERROR_CORRECT_LEVEL_M, 1373, 28, 19, 47, 10, 48},{30, ECLevel::ERROR_CORRECT_LEVEL_Q, 985, 30, 15, 24, 25, 25},{30, ECLevel::ERROR_CORRECT_LEVEL_H, 745, 30, 23, 15, 25, 16},
    {31, ECLevel::ERROR_CORRECT_LEVEL_L, 1843, 30, 13, 115, 3, 116},{31, ECLevel::ERROR_CORRECT_LEVEL_M, 1455, 28, 2, 46, 29, 47},{31, ECLevel::ERROR_CORRECT_LEVEL_Q, 1033, 30, 42, 24, 1, 25},{31, ECLevel::ERROR_CORRECT_LEVEL_H, 793, 30, 23, 15, 28, 16},
    {32, ECLevel::ERROR_CORRECT_LEVEL_L, 1955, 30, 17, 115, 0, 0},{32, ECLevel::ERROR_CORRECT_LEVEL_M, 1541, 28, 10, 46, 23, 47},{32, ECLevel::ERROR_CORRECT_LEVEL_Q, 1115, 30, 10, 24, 35, 25},{32, ECLevel::ERROR_CORRECT_LEVEL_H, 845, 30, 19, 15, 35, 16},
    {33, ECLevel::ERROR_CORRECT_LEVEL_L, 2071, 30, 17, 115, 1, 116},{33, ECLevel::ERROR_CORRECT_LEVEL_M, 1631, 28, 14, 46, 21, 47},{33, ECLevel::ERROR_CORRECT_LEVEL_Q, 1171, 30, 29, 24, 19, 25},{33, ECLevel::ERROR_CORRECT_LEVEL_H, 901, 30, 11, 15, 46, 16},
    {34, ECLevel::ERROR_CORRECT_LEVEL_L, 2191, 30, 13, 115, 6, 116},{34, ECLevel::ERROR_CORRECT_LEVEL_M, 1725, 28, 14, 46, 23, 47},{34, ECLevel::ERROR_CORRECT_LEVEL_Q, 1231, 30, 44, 24, 7, 25},{34, ECLevel::ERROR_CORRECT_LEVEL_H, 961, 30, 59, 16, 1, 17},
    {35, ECLevel::ERROR_CORRECT_LEVEL_L, 2306, 30, 12, 121, 7, 122},{35, ECLevel::ERROR_CORRECT_LEVEL_M, 1812, 28, 12, 47, 26, 48},{35, ECLevel::ERROR_CORRECT_LEVEL_Q, 1286, 30, 39, 24, 14, 25},{35, ECLevel::ERROR_CORRECT_LEVEL_H, 986, 30, 22, 15, 41, 16},
    {36, ECLevel::ERROR_CORRECT_LEVEL_L, 2434, 30, 6, 121, 14, 122},{36, ECLevel::ERROR_CORRECT_LEVEL_M, 1914, 28, 6, 47, 34, 48},{36, ECLevel::ERROR_CORRECT_LEVEL_Q, 1354, 30, 46, 24, 10, 25},{36, ECLevel::ERROR_CORRECT_LEVEL_H, 1054, 30, 2, 15, 64, 16},
    {37, ECLevel::ERROR_CORRECT_LEVEL_L, 2566, 30, 17, 122, 4, 123},{37, ECLevel::ERROR_CORRECT_LEVEL_M, 1992, 28, 29, 46, 14, 47},{37, ECLevel::ERROR_CORRECT_LEVEL_Q, 1426, 30, 49, 24, 10, 25},{37, ECLevel::ERROR_CORRECT_LEVEL_H, 1096, 30, 24, 15, 46, 16},
    {38, ECLevel::ERROR_CORRECT_LEVEL_L, 2702, 30, 4, 122, 18, 123},{38, ECLevel::ERROR_CORRECT_LEVEL_M, 2102, 28, 13, 46, 32, 47},{38, ECLevel::ERROR_CORRECT_LEVEL_Q, 1502, 30, 48, 24, 14, 25},{38, ECLevel::ERROR_CORRECT_LEVEL_H, 1142, 30, 42, 15, 32, 16},
    {39, ECLevel::ERROR_CORRECT_LEVEL_L, 2812, 30, 20, 117, 4, 118},{39, ECLevel::ERROR_CORRECT_LEVEL_M, 2216, 28, 40, 47, 7, 48},{39, ECLevel::ERROR_CORRECT_LEVEL_Q, 1582, 30, 43, 24, 22, 25},{39, ECLevel::ERROR_CORRECT_LEVEL_H, 1222, 30, 10, 15, 67, 16},
    {40, ECLevel::ERROR_CORRECT_LEVEL_L, 2956, 30, 19, 118, 6, 119},{40, ECLevel::ERROR_CORRECT_LEVEL_M, 2334, 28, 18, 47, 31, 48},{40, ECLevel::ERROR_CORRECT_LEVEL_Q, 1666, 30, 34, 24, 34, 25},{40, ECLevel::ERROR_CORRECT_LEVEL_H, 1276, 30, 20, 15, 61, 16}
};
map<int, QrReminderBits> qrRemainderMap = {
    {1, {1, 0}},   {2, {2, 7}},   {3, {3, 7}},   {4, {4, 7}},   {5, {5, 7}},
    {6, {6, 7}},   {7, {7, 7}},   {8, {8, 0}},   {9, {9, 0}},   {10, {10, 0}},
    {11, {11, 0}}, {12, {12, 0}}, {13, {13, 0}}, {14, {14, 3}}, {15, {15, 3}},
    {16, {16, 3}}, {17, {17, 3}}, {18, {18, 3}}, {19, {19, 3}}, {20, {20, 3}},
    {21, {21, 4}}, {22, {22, 4}}, {23, {23, 4}}, {24, {24, 4}}, {25, {25, 4}},
    {26, {26, 4}}, {27, {27, 4}}, {28, {28, 3}}, {29, {29, 3}}, {30, {30, 3}},
    {31, {31, 3}}, {32, {32, 3}}, {33, {33, 3}}, {34, {34, 3}}, {35, {35, 0}},
    {36, {36, 0}}, {37, {37, 0}}, {38, {38, 0}}, {39, {39, 0}}, {40, {40, 0}}
};
const vector<vector<int>> ALIGNMENT_TABLE = {
    /* V2  */ {6, 18},
    /* V3  */ {6, 22},
    /* V4  */ {6, 26},
    /* V5  */ {6, 30},
    /* V6  */ {6, 34},
    /* V7  */ {6, 22, 38},
    /* V8  */ {6, 24, 42},
    /* V9  */ {6, 26, 46},
    /* V10 */ {6, 28, 50},
    /* V11 */ {6, 30, 54},
    /* V12 */ {6, 32, 58},
    /* V13 */ {6, 34, 62},
    /* V14 */ {6, 26, 46, 66},
    /* V15 */ {6, 26, 48, 70},
    /* V16 */ {6, 26, 50, 74},
    /* V17 */ {6, 30, 54, 78},
    /* V18 */ {6, 30, 56, 82},
    /* V19 */ {6, 30, 58, 86},
    /* V20 */ {6, 34, 62, 90},
    /* V21 */ {6, 28, 50, 72, 94},
    /* V22 */ {6, 26, 50, 74, 98},
    /* V23 */ {6, 30, 54, 78, 102},
    /* V24 */ {6, 28, 54, 80, 106},
    /* V25 */ {6, 32, 58, 84, 110},
    /* V26 */ {6, 30, 58, 86, 114},
    /* V27 */ {6, 34, 62, 90, 118},
    /* V28 */ {6, 26, 50, 74, 98, 122},
    /* V29 */ {6, 30, 54, 78, 102, 126},
    /* V30 */ {6, 26, 52, 78, 104, 130},
    /* V31 */ {6, 30, 56, 82, 108, 134},
    /* V32 */ {6, 34, 60, 86, 112, 138},
    /* V33 */ {6, 30, 58, 86, 114, 142},
    /* V34 */ {6, 34, 62, 90, 118, 146},
    /* V35 */ {6, 30, 54, 78, 102, 126, 150},
    /* V36 */ {6, 24, 50, 76, 102, 128, 154},
    /* V37 */ {6, 28, 54, 80, 106, 132, 158},
    /* V38 */ {6, 32, 58, 84, 110, 136, 162},
    /* V39 */ {6, 26, 54, 82, 110, 138, 166},
    /* V40 */ {6, 30, 58, 86, 114, 142, 170}
};
const map<QrMode, string> MODE_INDICATOR = {
    {QrMode::NUMERIC,      "0001"},
    {QrMode::ALPHANUMERIC, "0010"},
    {QrMode::BYTE,         "0100"},
    {QrMode::KANJI,        "1000"}
};

ECLevel QRCode::getECLevel(string message, ECLevel ecLevel){
    return ecLevel;
}

QrMode QRCode::getMode(string message){
    if (this->isNumeric(message)) return QrMode::NUMERIC;
    return QrMode::BYTE;
}

int QRCode::getSmallestVersion(string message, QrMode mode, ECLevel ecLevel){
    const int messageLen = message.length();
    int version = 0;
    for(auto row: CAPACITY_TABLE){
        int currentLimit = 0;
        if(row.ec != ecLevel) continue;
        switch(mode){
            case QrMode::NUMERIC:      currentLimit = row.maxNumeric; break;
            case QrMode::ALPHANUMERIC: currentLimit = row.maxAlpha;   break;
            case QrMode::BYTE:         currentLimit = row.maxByte;    break;
            case QrMode::KANJI:        currentLimit = row.maxByte / 2; break;
        }
        if (messageLen <= currentLimit) {
            return row.version;
        }
    }
    return version;
}
string QRCode::getModeIndicator(QrMode mode){
    string modeIndicator = "";
    auto it = MODE_INDICATOR.find(mode);
    if(it != MODE_INDICATOR.end()) modeIndicator = it->second;
    return modeIndicator;
}

int QRCode::getCharacterCountBits(int version, QrMode mode){
    switch (mode) {
        case QrMode::NUMERIC:
            if (version <= 9)  return 10;
            if (version <= 26) return 12;
            return 14;
        case QrMode::ALPHANUMERIC:
            if (version <= 9)  return 9;
            if (version <= 26) return 11;
            return 13;
        case QrMode::BYTE:
            if (version <= 9)  return 8;
            return 16;
        case QrMode::KANJI:
            if (version <= 9)  return 8;
            if (version <= 26) return 10;
            return 12;
    }
    return 0;
}

string QRCode::getCharacterCountIndicator(int version, QrMode mode, string message){
    string characterCountIndicator = "";
    int messageLen = message.length();
    int characterCountBits = this->getCharacterCountBits(version, mode);
    characterCountIndicator = this->getBitStream(characterCountBits, message.length());
    return characterCountIndicator;
}

string QRCode::byteModeEncoding(const string& message){
    string bitStream = "";
    for (unsigned char ch : message) {
        bitStream += this->getBitStream(8, (int)ch);
    }
    return bitStream;
}

string QRCode::encode(string message, QrMode mode){
    string encodedBitStream = "";
    switch(mode){
        case QrMode::NUMERIC:  encodedBitStream = this->numericModeEncoding(message); break;
        case QrMode::BYTE:     encodedBitStream = this->byteModeEncoding(message);    break;
        default:               encodedBitStream = this->byteModeEncoding(message);    break;
    }
    return encodedBitStream;
}

string QRCode::addBits(string modeIndicator, string characterCountIndicator, string encodedBitStream){
    return (modeIndicator+characterCountIndicator+encodedBitStream);
}
int QRCode::getRequiredBits(int version, ECLevel ecLevel){
    int bits = 0, totalDataCodewords = 0;
    for(auto row: EC_TABLE){
        if(row.version == version && row.ec == ecLevel){
            totalDataCodewords = row.totalDataCodewords;
            break;
        }
    }
    bits = totalDataCodewords*8;
    return bits;
}
string QRCode::addTerminatorBits(string bitStream, int bitSize){
    int maxCnt = 4;
    int bitStreamSize = bitStream.length();
    int difference = (bitSize-bitStreamSize);
    while(difference > 0){
        if(maxCnt <= 0) break;
        bitStream += "0";
        difference -= 1;
        maxCnt -= 1;
    }
    return bitStream;
}
string QRCode::makeBiStreamMultipleOfEight(string bitStream){
    int bitSize = bitStream.length();
    while(bitSize%8 != 0){
        bitStream += "0";
        bitSize += 1;
    }
    return bitStream;
}

string QRCode::padBitStream(string bitStream, int bitSize){
    string bitStreamOne = "00010001";
    string bitStreamTwo = "11101100";
    int bitStreamSize = bitStream.length();
    int difference = (bitSize-bitStreamSize);
    int padCount = (difference/8);
    bool padSecond = true;
    while(padCount > 0){
        string padBits = padSecond?bitStreamTwo:bitStreamOne;
        bitStream += padBits;
        padCount -= 1;
        padSecond = !padSecond;
    }
    return bitStream;
}

vector<string> QRCode::divideBitStreamInEightBits(string bitStream){
    vector<string> eightBitStreamList;
    int bitSize = 8;
    while(bitStream.length() > 0){
        eightBitStreamList.push_back(bitStream.substr(0,bitSize));
        bitStream = bitStream.substr(bitSize);
    }
    return eightBitStreamList;
}

tuple<int,int,int,int,int> QRCode::getGroupAndBlockBits(int version, ECLevel ecLevel){
    int groupOneBlock = 0, groupTwoBlock = 0;
    int groupOneBlockCodeWords = 0, groupTwoBlockCodeWords = 0;
    int ecCodewordsPerBlock = 0;
    for(auto row: EC_TABLE){
        if(row.version == version && row.ec == ecLevel){
            ecCodewordsPerBlock = row.ecCodewordsPerBlock;  
            groupOneBlock = row.group1Blocks;
            groupOneBlockCodeWords = row.group1DataCodewordsPerBlock;   
            groupTwoBlock = row.group2Blocks;
            groupTwoBlockCodeWords = row.group2DataCodewordsPerBlock;
            break;
        }
    }
    return tie(ecCodewordsPerBlock, groupOneBlock, groupOneBlockCodeWords, groupTwoBlock, groupTwoBlockCodeWords); 
}

tuple<int, vector<vector<string>>,vector<vector<string>>> QRCode::groupBitStreamByBlock(int version, ECLevel ecLevel, vector<string> eightBitStreamList){
    int groupOneBlock, groupTwoBlock;
    int groupOneBlockCodeWords, groupTwoBlockCodeWords;
    int ecCodewordsPerBlock;
    vector<vector<string>> groupOneBitStream, groupTwoBitStream;
    queue<string> qBitStream;
    tie(ecCodewordsPerBlock, groupOneBlock, groupOneBlockCodeWords, groupTwoBlock, groupTwoBlockCodeWords) = this->getGroupAndBlockBits(version,ecLevel);
    for(string eachBitStream: eightBitStreamList){
        qBitStream.push(move(eachBitStream));
    }
    groupOneBitStream = this->allocateBlockBits(groupOneBlock, groupOneBlockCodeWords, qBitStream);
    groupTwoBitStream = this->allocateBlockBits(groupTwoBlock, groupTwoBlockCodeWords, qBitStream);
    return tie(ecCodewordsPerBlock, groupOneBitStream, groupTwoBitStream);
}

vector<int> QRCode::generateGeneratorCodeWords(int ecCodeWord){
    vector<int> poly = {1};
    for (int i = 0; i < ecCodeWord; i++) {
        vector<int> nextPoly(poly.size() + 1, 0);
        for (int j = 0; j < poly.size(); j++) {
            nextPoly[j] ^= poly[j]; 
            nextPoly[j + 1] ^= gfMul(poly[j], EXP[i]);
        }
        poly = nextPoly;
    }
    return poly;
}

vector<int> QRCode::generateMessageCodeWords(vector<string> blockBitStream){
    vector<int> messageCodeWord;
    for(string eachStream: blockBitStream){
        messageCodeWord.push_back(this->getIntegerOfBitStream(8, eachStream));
    }
    return messageCodeWord;
}

vector<int> QRCode::generateErrorCodeWords(const vector<int> messageCodeWord,
                                           const vector<int> generatorCodeWord)
{
    int ecCount = generatorCodeWord.size() - 1;

    vector<int> work = messageCodeWord;
    work.resize(messageCodeWord.size() + ecCount, 0);

    for (int i = 0; i < messageCodeWord.size(); i++)
    {
        int factor = work[i];

        if (factor == 0)
            continue;

        int factorLog = LOG[factor];

        for (int j = 0; j <= ecCount; j++)
        {
            if (generatorCodeWord[j] == 0)
                continue;

            work[i + j] ^= EXP[factorLog + LOG[generatorCodeWord[j]]];
        }
    }

    vector<int> errorCodeWords(work.end() - ecCount, work.end());

    return errorCodeWords;
}

vector<int> QRCode::interleaveBlockMessageCodeWord(int version, ECLevel ecLevel, vector<vector<int>> groupOneMessageCodeWord,vector<vector<int>> groupTwoMessageCodeWord){
    int groupOneBlock, groupTwoBlock;
    int groupOneBlockCodeWords, groupTwoBlockCodeWords;
    int ecCodewordsPerBlock;
    vector<int> interleavedMessageCodeWord;
    tie(ecCodewordsPerBlock, groupOneBlock, groupOneBlockCodeWords, groupTwoBlock, groupTwoBlockCodeWords) = this->getGroupAndBlockBits(version, ecLevel);
    if((groupOneBlock + groupTwoBlock) <= 1){
        for(vector<int> eachBlock: groupOneMessageCodeWord){
            for(int eachCodeWord: eachBlock){
                interleavedMessageCodeWord.push_back(eachCodeWord);
            }
        }
    }else{
        int colCount = 0;
        const int maxColumn = (groupTwoBlockCodeWords > groupOneBlockCodeWords)?groupTwoBlockCodeWords:groupOneBlockCodeWords;
        vector<queue<int>> qBlockOne, qBlockTwo;
        qBlockOne = this->generateMultiDimensionQueue(groupOneMessageCodeWord);
        qBlockTwo = this->generateMultiDimensionQueue(groupTwoMessageCodeWord);
        while(colCount < maxColumn){
            for(queue<int> &eachQ: qBlockOne){
                if (!eachQ.empty()) {
                    interleavedMessageCodeWord.push_back(eachQ.front());
                    eachQ.pop();
                }
            }
            for(queue<int> &eachQ: qBlockTwo){
                if (!eachQ.empty()) {
                    interleavedMessageCodeWord.push_back(eachQ.front());
                    eachQ.pop();
                }
            }
            colCount = colCount+1;
        }
    }
    return interleavedMessageCodeWord;
}

vector<int> QRCode::interleaveBlockErrorCodeWord(int version, ECLevel ecLevel, vector<vector<int>> groupOneErrorCodeWord, vector<vector<int>> groupTwoErrorCodeWord){
    int groupOneBlock, groupTwoBlock;
    int groupOneBlockCodeWords, groupTwoBlockCodeWords;
    int ecCodewordsPerBlock;
    vector<int> interleavedErrorCodeWord;
    tie(ecCodewordsPerBlock, groupOneBlock, groupOneBlockCodeWords, groupTwoBlock, groupTwoBlockCodeWords) = this->getGroupAndBlockBits(version, ecLevel);
    if((groupOneBlock + groupTwoBlock) <= 1){
        for(vector<int> eachBlock: groupOneErrorCodeWord){
            for(int eachCodeWord: eachBlock){
                interleavedErrorCodeWord.push_back(eachCodeWord);
            }
        }
    }else{
        int colCount = 0;
        vector<queue<int>> qBlockOne, qBlockTwo;
        qBlockOne = this->generateMultiDimensionQueue(groupOneErrorCodeWord);
        qBlockTwo = this->generateMultiDimensionQueue(groupTwoErrorCodeWord);
        while(colCount < ecCodewordsPerBlock){
            for(queue<int> &eachQ: qBlockOne){
                if (!eachQ.empty()) {
                    interleavedErrorCodeWord.push_back(eachQ.front());
                    eachQ.pop();
                }
            }
            for(queue<int> &eachQ: qBlockTwo){
                if (!eachQ.empty()) {
                    interleavedErrorCodeWord.push_back(eachQ.front());
                    eachQ.pop();
                }
            }
            colCount = colCount+1;
        }
    }
    return interleavedErrorCodeWord;
}

vector<int> QRCode::mergeMessageAndErrorCodeWords(vector<int> interleavedMessageCodeWord, vector<int> interleavedErrorCodeWord){
    vector<int> mergedMessageAndErrorCodeWords;
    for(int eachCodeWord: interleavedMessageCodeWord){
        mergedMessageAndErrorCodeWords.push_back(eachCodeWord);
    }
    for(int eachCodeWord: interleavedErrorCodeWord){
        mergedMessageAndErrorCodeWords.push_back(eachCodeWord);
    }
    return mergedMessageAndErrorCodeWords;
}

string QRCode::convertMergedCodeWordToBitStream(vector<int> mergedCodeWord){
    string finalBitStream = "";
    for(int eachCodeWord: mergedCodeWord){
        finalBitStream += this->getBitStream(8, eachCodeWord);
    }
    // cout<<"Final BitStream (Merged Message and Error CodeWords): ";
    // cout<<finalBitStream<<endl;
    return finalBitStream;
}

string QRCode::addRemainderBits(int version, ECLevel ecLevel, string mergedBitStream){
    int groupOneBlock, groupTwoBlock;
    int groupOneBlockCodeWords, groupTwoBlockCodeWords;
    int ecCodewordsPerBlock;
    string finalBitStream = mergedBitStream;
    int reminderBits = this->getFinalMessageReminderBits(version);
    int requiredBits = this->getRequiredBits(version, ecLevel);
    const int bitLen = finalBitStream.length();
    bool reminderBitsAdded = false;
    tie(ecCodewordsPerBlock, groupOneBlock, groupOneBlockCodeWords, groupTwoBlock, groupTwoBlockCodeWords) = this->getGroupAndBlockBits(version, ecLevel); 
    return finalBitStream;
}

vector<vector<Module>> QRCode::setFinderPattern(int version, QrMode mode, ECLevel ecLevel, vector<vector<Module>> matrix){
    int size = this->getModule(version);
    vector<vector<int>> finder = {
            {1,1,1,1,1,1,1},
            {1,0,0,0,0,0,1},
            {1,0,1,1,1,0,1},
            {1,0,1,1,1,0,1},
            {1,0,1,1,1,0,1},
            {1,0,0,0,0,0,1},
            {1,1,1,1,1,1,1}
        };
    matrix = this->setMatrixPattern(version, 0, 0, finder, matrix);
    matrix = this->setMatrixPattern(version, 0, size - 7, finder, matrix);
    matrix = this->setMatrixPattern(version, size - 7, 0, finder, matrix); 
    return matrix;
}

vector<vector<Module>> QRCode::setSeparatorLines(
    int version,
    QrMode mode,
    ECLevel ecLevel,
    vector<vector<Module>> matrix)
{
    int size = getModule(version);

    auto reserve = [&](int r, int c)
    {
        if (r >= 0 && r < size &&
            c >= 0 && c < size &&
            matrix[r][c].status == EMPTY)
        {
            matrix[r][c].value = 0;
            matrix[r][c].status = RESERVED;
        }
    };

    for (int i = 0; i < 8; i++) {
        reserve(7, i);
        reserve(i, 7);
    }

    for (int i = 0; i < 8; i++) {
        reserve(7, size - 1 - i);
        reserve(i, size - 8);
    }

    for (int i = 0; i < 8; i++) {
        reserve(size - 8, i);
        reserve(size - 1 - i, 7);
    }

    return matrix;
}

vector<vector<Module>> QRCode::setTimingLines(int version, QrMode mode, ECLevel ecLevel, vector<vector<Module>> matrix){
    int size = this->getModule(version);
    for (int i = 8; i < size - 8; ++i) {
        int timingBit = (i % 2 == 0) ? 1 : 0;
        if (matrix[6][i].status == EMPTY) {
            matrix[6][i].value = timingBit;  
            matrix[6][i].status = RESERVED;
        }
        if (matrix[i][6].status == EMPTY) {
            matrix[i][6].value = timingBit;  
            matrix[i][6].status = RESERVED;
        }
    }
    return matrix;
}

vector<vector<Module>> QRCode::setDarkModule(int version, QrMode mode, ECLevel ecLevel, vector<vector<Module>> matrix){
    matrix[4 * version + 9][8].value = 1;
    matrix[4 * version + 9][8].status = RESERVED;
    return matrix;
}

vector<vector<Module>> QRCode::reserveFormatInfo(
    int version,
    QrMode mode,
    ECLevel ecLevel,
    vector<vector<Module>> matrix)
{
    int size = getModule(version);

    for (int c = 0; c <= 5; c++)
        matrix[8][c].status = RESERVED;

    matrix[8][7].status = RESERVED;
    matrix[8][8].status = RESERVED;

    for (int r = 0; r <= 5; r++)
        matrix[r][8].status = RESERVED;

    matrix[7][8].status = RESERVED;
    matrix[8][8].status = RESERVED;

    for (int c = size - 8; c < size; c++)
        matrix[8][c].status = RESERVED;

    for (int r = size - 7; r < size; r++)
        matrix[r][8].status = RESERVED;

    return matrix;
}

vector<vector<Module>> QRCode::reserveVersionInfo(int version, QrMode mode, ECLevel ecLevel, vector<vector<Module>> matrix){
    int size = this->getModule(version);
    
    if (version >= 7) {
        for (int c = 0; c < 6; ++c) {
            for (int r = size - 11; r < size - 8; ++r) {
                matrix[r][c].status = RESERVED;
            }
        }
        
        for (int r = 0; r < 6; ++r) {
            for (int c = size - 11; c < size - 8; ++c) {
                matrix[r][c].status = RESERVED;
            }
        }
    }
    
    return matrix;
}

vector<vector<Module>> QRCode::setAlignmentPattern(int version, QrMode mode, ECLevel ecLevel, vector<vector<Module>> matrix){
    if(version < 2) return matrix;
    int size = this->getModule(version);
    vector<int> alignCenters = ALIGNMENT_TABLE[version - 2];
    vector<vector<int>> alignmentPattern = {
        {1,1,1,1,1},
        {1,0,0,0,1},
        {1,0,1,0,1},
        {1,0,0,0,1},
        {1,1,1,1,1}
    };
    for (int rCenter : alignCenters) {
        for (int cCenter : alignCenters) {
            if ((rCenter < 10 && cCenter < 10) || 
                (rCenter < 10 && cCenter > size - 10) || 
                (rCenter > size - 10 && cCenter < 10)) {
                continue;
            }
            matrix = this->setMatrixPattern(version, rCenter - 2, cCenter - 2, alignmentPattern, matrix);
        }
    }
    return matrix;
}

vector<vector<Module>> QRCode::setBitStream(int version, QrMode mode, ECLevel ecLevel, string bitStream, vector<vector<Module>> matrix){
    int bitIndex = 0;
    int bitLength = bitStream.length();
    bool movingUp = true;
    int size = this->getModule(version);
    for (int col = size - 1; col > 0; col -= 2) {
        if (col == 6) col--; 
        int rowStart = movingUp ? size - 1 : 0;
        int rowEnd = movingUp ? -1 : size;
        int rowStep = movingUp ? -1 : 1;
        for (int row = rowStart; row != rowEnd; row += rowStep) {
            for (int colOffset = 0; colOffset < 2; ++colOffset) {
                int targetCol = col - colOffset;
                if (matrix[row][targetCol].status == EMPTY) {
                    if (bitIndex < bitLength) {
                        matrix[row][targetCol].value = (bitStream[bitIndex] == '1') ? 1 : 0;
                        matrix[row][targetCol].status = DATA;
                        bitIndex++;
                    } else {
                        matrix[row][targetCol].value = 0;
                        matrix[row][targetCol].status = DATA;
                    }
                }
            }
        }
        movingUp = !movingUp;
    }
    return matrix;
}

vector<vector<Module>> QRCode::applyMask(int version, QrMode mode, ECLevel ecLevel, vector<vector<Module>> matrix, int maskPattern){
    int size = this->getModule(version);
    for (int r = 0; r < size; ++r) {
        for (int c = 0; c < size; ++c) {
            if (matrix[r][c].status == DATA) {
                bool invert = false;
                switch (maskPattern) {
                    case 0: invert = ((r + c) % 2 == 0); break;
                    case 1: invert = (r % 2 == 0); break;
                    case 2: invert = (c % 3 == 0); break;
                    case 3: invert = ((r + c) % 3 == 0); break;
                    case 4: invert = ((r / 2 + c / 3) % 2 == 0); break;
                    case 5: invert = ((r * c) % 2 + (r * c) % 3 == 0); break;
                    case 6: invert = (((r * c) % 2 + (r * c) % 3) % 2 == 0); break;
                    case 7: invert = (((r + c) % 2 + (r * c) % 3) % 2 == 0); break;
                }
                if (invert) matrix[r][c].value ^= 1;
            }
        }
    }
    return matrix;
}

string QRCode::generateFormatBits(ECLevel ecLevel, int maskNum){
    int ecBits = 0;
    if (ecLevel == ECLevel::ERROR_CORRECT_LEVEL_L) ecBits = 1; 
    else if (ecLevel == ECLevel::ERROR_CORRECT_LEVEL_M) ecBits = 0;
    else if (ecLevel == ECLevel::ERROR_CORRECT_LEVEL_Q) ecBits = 3; 
    else if (ecLevel == ECLevel::ERROR_CORRECT_LEVEL_H) ecBits = 2;
    int data = (ecBits << 3) | maskNum;
    int g = 0b10100110111; // Generator polynomial: x^10 + x^8 + x^5 + x^4 + x^2 + x + 1
    int rem = data << 10;
    for (int i = 4; i >= 0; --i) {
        if ((rem >> (i + 10)) & 1) {
            rem ^= (g << i);
        }
    }
    int result = (data << 10) | rem;
    result ^= 0b101010000010010; // Mask string XOR complement step
    string bitStr = "";
    for (int i = 14; i >= 0; --i) bitStr += ((result >> i) & 1) ? '1' : '0';
    return bitStr;
}

vector<vector<Module>> QRCode::writeFormatInfo(int version, string formatBits, vector<vector<Module>> matrix){
    int size = this->getModule(version);
    vector<pair<int, int>> copy1Coords = {
        {8,0}, {8,1}, {8,2}, {8,3}, {8,4}, {8,5}, {8,7}, {8,8},
        {7,8}, {5,8}, {4,8}, {3,8}, {2,8}, {1,8}, {0,8}
    };
    vector<pair<int, int>> copy2Coords;
    for (int r = size - 1; r >= size - 7; --r) {
        copy2Coords.push_back({r, 8});
    }
    for (int c = size - 8; c < size; ++c) {
        copy2Coords.push_back({8, c});
    }

    for (int i = 0; i < 15; ++i) {
        int bit = (formatBits[i] == '1') ? 1 : 0;
        matrix[copy1Coords[i].first][copy1Coords[i].second].value = bit;
        matrix[copy2Coords[i].first][copy2Coords[i].second].value = bit;
    }
    return matrix;
}

string QRCode::generateVersionBits(int version) {
    int g = 0b1111100100101; // Generator polynomial: x^12 + x^11 + x^10 + x^9 + x^8 + x^5 + x^2 + 1
    long long rem = (long long)version << 12;
    for (int i = 5; i >= 0; --i) {
        if ((rem >> (i + 12)) & 1) {
            rem ^= ((long long)g << i);
        }
    }
    long long result = ((long long)version << 12) | rem;
    string bitStr = "";
    for (int i = 17; i >= 0; --i) bitStr += ((result >> i) & 1) ? '1' : '0';
    return bitStr;
}

vector<vector<Module>> QRCode::writeVersionInfo(int version, string versionBits, vector<vector<Module>> matrix){
    if (version < 7) return matrix;
    int size = this->getModule(version);
    for (int k = 0; k < 18; ++k) {
        int bit = (versionBits[17 - k] == '1') ? 1 : 0;
        matrix[size - 11 + (k / 6)][k % 6].value = bit;
        matrix[k % 6][size - 11 + (k / 6)].value = bit;
    }
    return matrix;
}

vector<vector<Module>> QRCode::getQRCode(string message, ECLevel ecLevel){
    vector<vector<string>> groupOneBitStream, groupTwoBitStream;
    vector<vector<int>> groupOneMessageCodeWord, groupTwoMessageCodeWord, groupOneErrorCodeWord, groupTwoErrorCodeWord;
    string bitStream;
    int version;
    QrMode mode;
    vector<vector<Module>> matrix;
    tie(version, mode, ecLevel, bitStream) = this->getEncodedBitStream(message, ecLevel);
    tie(groupOneBitStream, groupTwoBitStream, groupOneMessageCodeWord, groupTwoMessageCodeWord, groupOneErrorCodeWord, groupTwoErrorCodeWord) = this->getErrorCodeWords(version, mode, ecLevel, bitStream);
    string finalBitStream = this->structureFinalBitStream(version, mode, ecLevel, groupOneMessageCodeWord, groupTwoMessageCodeWord, groupOneErrorCodeWord, groupTwoErrorCodeWord);
    matrix = this->modulePlacement(version, mode, ecLevel, finalBitStream);
    return matrix;
}

int QRCode::getBestMask(int version, QrMode mode, ECLevel ecLevel, string bitStream){
    int bestMask = 0;
    int minPenalty = 2000000000;
    for (int testMask = 0; testMask < 8; ++testMask) {
        vector<vector<Module>> matrix;
        matrix = this->maskingFuncGroup(version, mode, ecLevel, bitStream, testMask);
        int currentPenalty = this->calculatePenalty(version, matrix);
        if (currentPenalty < minPenalty) {
            minPenalty = currentPenalty;
            bestMask = testMask;
        }
    }
    return bestMask;
}

vector<vector<Module>> QRCode::setMatrix(int version, QrMode mode, ECLevel ecLevel, vector<vector<Module>> matrix){
    int size = this->getModule(version);
    matrix.resize(size, vector<Module>(size));
    return matrix;
}

tuple<int, QrMode, ECLevel, string> QRCode::getEncodedBitStream(string message, ECLevel ecLevel){
    ECLevel ecLevel1 = this->getECLevel(message, ecLevel);
    QrMode mode = this->getMode(message);
    int version = this->getSmallestVersion(message, mode, ecLevel1);
    string modeIndicator = this->getModeIndicator(mode);
    string characterCountIndicator = this->getCharacterCountIndicator(version, mode, message);
    string encodedBitStream = this->encode(message, mode);
    string bitStream = this->addBits(modeIndicator, characterCountIndicator, encodedBitStream);
    int requiredBits = this->getRequiredBits(version, ecLevel1);
    bitStream = this->addTerminatorBits(bitStream, requiredBits);
    bitStream = this->makeBiStreamMultipleOfEight(bitStream);
    bitStream = this->padBitStream(bitStream, requiredBits);
    return tie(version, mode, ecLevel1, bitStream);
}

tuple<vector<vector<string>>, vector<vector<string>>, vector<vector<int>>, vector<vector<int>>,vector<vector<int>>,vector<vector<int>>> QRCode::getErrorCodeWords(int version, QrMode mode, ECLevel ecLevel, string bitStream){
    vector<vector<string>> groupOneBitStream, groupTwoBitStream;
    vector<vector<int>> groupOneMessageCodeWord, groupTwoMessageCodeWord, groupOneErrorCodeWord, groupTwoErrorCodeWord;
    int ecCodewordsPerBlock = 0;
    vector<int> generatorCodeWord;
    vector<string> eightBitStreamList = this->divideBitStreamInEightBits(bitStream);
    tie(ecCodewordsPerBlock, groupOneBitStream, groupTwoBitStream) = this->groupBitStreamByBlock(version, ecLevel, eightBitStreamList);
    this->generateLogAntiLog();
    generatorCodeWord = this->generateGeneratorCodeWords(ecCodewordsPerBlock);
    tie(groupOneMessageCodeWord, groupOneErrorCodeWord) = this->allocateBlockCodeWord(generatorCodeWord, groupOneBitStream);
    tie(groupTwoMessageCodeWord, groupTwoErrorCodeWord) = this->allocateBlockCodeWord(generatorCodeWord, groupTwoBitStream);
    return tie(groupOneBitStream, groupTwoBitStream, groupOneMessageCodeWord, groupTwoMessageCodeWord, groupOneErrorCodeWord, groupTwoErrorCodeWord);
}

string QRCode::structureFinalBitStream(int version, QrMode mode, ECLevel ecLevel, vector<vector<int>> groupOneMessageCodeWord, vector<vector<int>> groupTwoMessageCodeWord,vector<vector<int>> groupOneErrorCodeWord, vector<vector<int>> groupTwoErrorCodeWord){
    string finalBitStream = "";
    vector<int> interleavedMessageCodeWord = this->interleaveBlockMessageCodeWord(version, ecLevel, groupOneMessageCodeWord, groupTwoMessageCodeWord);
    vector<int> interleavedErrorCodeWord = this->interleaveBlockErrorCodeWord(version, ecLevel, groupOneErrorCodeWord, groupTwoErrorCodeWord);
    vector<int> mergedMessageAndErrorCodeWords =  this->mergeMessageAndErrorCodeWords(interleavedMessageCodeWord, interleavedErrorCodeWord);
    string mergedBitStream = this->convertMergedCodeWordToBitStream(mergedMessageAndErrorCodeWords);
    finalBitStream = this->addRemainderBits(version, ecLevel, mergedBitStream);
    return finalBitStream;
}

vector<vector<Module>> QRCode::maskingFuncGroup(int version, QrMode mode, ECLevel ecLevel, string bitStream, int maskPattern){
    vector<vector<Module>> matrix;
    matrix = this->setMatrix(version, mode, ecLevel, matrix);
    matrix = this->setFinderPattern(version, mode, ecLevel, matrix);
    matrix = this->setSeparatorLines(version, mode, ecLevel, matrix);
    matrix = this->setTimingLines(version, mode, ecLevel, matrix);
    matrix = this->setAlignmentPattern(version, mode, ecLevel, matrix);
    
    matrix = this->setDarkModule(version, mode, ecLevel, matrix);
    matrix = this->reserveFormatInfo(version, mode, ecLevel, matrix);
    matrix = this->reserveVersionInfo(version, mode, ecLevel, matrix);
    matrix = this->setBitStream(version, mode, ecLevel, bitStream, matrix);
    matrix = this->applyMask(version, mode, ecLevel, matrix, maskPattern);
    string formatTmp = this->generateFormatBits(ecLevel, maskPattern);
    matrix = this->writeFormatInfo(version, formatTmp, matrix);
    if (version >= 7) {
        string versionTmp = this->generateVersionBits(version);
        matrix = this->writeVersionInfo(version, versionTmp, matrix);
    }
    return matrix;
}

vector<vector<Module>> QRCode::modulePlacement(int version, QrMode mode, ECLevel ecLevel, string bitStream){
    vector<vector<Module>> matrix;
    int bestMask = this->getBestMask(version, mode, ecLevel, bitStream);
    matrix = this->maskingFuncGroup(version, mode, ecLevel, bitStream, bestMask);
    // this->printMatrix(version, matrix);
    this->generatePNG(matrix, "qr.png", 12, 4);
    // this->generateBMP(matrix, "qr.bmp", 12, 4);
    // this->generateImage(matrix, "qr.pgm");
    return matrix;
}

string QRCode::getBitStream(int bitSize, int number){
    string bitStream = "";
    vector<int> bits(bitSize, 0);
    for (int i = (bitSize-1); i >= 0; i--){
        bits[i] = number&1;
        number >>= 1;
    }
    for(int x: bits) bitStream += to_string(x);
    return bitStream;
}

int QRCode::getIntegerOfBitStream(int bitSize, string bitStream)
{
    int value = 0;

    for (int i = 0; i < bitSize; i++)
    {
        value <<= 1;

        if (bitStream[i] == '1')
            value |= 1;
    }

    return value;
}

bool QRCode::isNumeric(string message){
    bool isNumeric = true;
    for(char ch: message){
        if(ch >= '0' && ch <= '9') continue;
        return false;
    }
    return isNumeric;
}

string QRCode::numericModeEncoding(string message){
    string bitStream = "";
    while(message.length() > 0){
        string subString = message.substr(0, 3);
        int subStringLen = subString.length();
        int bitSize = 4;
        if(subStringLen == 3) bitSize = 10;
        else if(subStringLen == 2) bitSize = 7; 
        bitStream += this->getBitStream(bitSize, stoi(subString));
        message = (message.length() > 3)?message.substr(3,message.length()-1):"";
    }
    return bitStream;
}

vector<vector<string>> QRCode::allocateBlockBits(int numOfBlock, int codeWordsPerBlock, queue<string>& eightBitStream){
    vector<vector<string>> groupBlockBitStream;
    if(eightBitStream.empty()) return groupBlockBitStream;
    for(int x=1; x<=numOfBlock; x++){
        int counter = codeWordsPerBlock;
        vector<string> tmpBitStream;
        while(counter > 0){
            tmpBitStream.push_back(eightBitStream.front());
            counter = counter-1;
            eightBitStream.pop();
        }
        groupBlockBitStream.push_back(tmpBitStream);
    }
    return groupBlockBitStream;
}

tuple<array<int, 256>,array<int, 512>> QRCode::generateLogAntiLog(){
    int val = 1;
    for (int i = 0; i < 255; i++) {
        EXP[i] = val;
        LOG[val] = i;
        
        val <<= 1;
        if (val & 0x100) {
            val ^= 285;
        }
    }
    for (int i = 255; i < 512; i++) {
        EXP[i] = EXP[i - 255];
    }
    return tie(LOG, EXP);
}

inline int QRCode::gfMul(int a, int b){
    if (a == 0 || b == 0) return 0;
    return EXP[LOG[a] + LOG[b]];
}

tuple<vector<vector<int>>, vector<vector<int>>> QRCode::allocateBlockCodeWord(vector<int> generatorCodeWord, vector<vector<string>> groupBitStream){
    vector<vector<int>> groupMessageCodeWord, groupErrorCodeWord;
    for(vector<string> eachBlock: groupBitStream){
        vector<int> eachMessageCodeWord, eachErrorCodeWord;
        eachMessageCodeWord = this->generateMessageCodeWords(eachBlock);
        eachErrorCodeWord = this->generateErrorCodeWords(eachMessageCodeWord, generatorCodeWord);
        groupMessageCodeWord.push_back(eachMessageCodeWord);
        groupErrorCodeWord.push_back(eachErrorCodeWord);
    }
    return tie(groupMessageCodeWord, groupErrorCodeWord);
}

vector<queue<int>> QRCode::generateMultiDimensionQueue(vector<vector<int>> blockCodeWord){
    vector<queue<int>> qBlockCodeWord;
    for(vector<int> eachBlock: blockCodeWord){
        queue<int> qTmp;
        for(int eachCodeWord: eachBlock){
            qTmp.push(eachCodeWord);
        }
        qBlockCodeWord.push_back(move(qTmp));
    }
    return qBlockCodeWord;
}

int QRCode::getFinalMessageReminderBits(int version){
    int bits;
    auto it = qrRemainderMap.find(version);
    if (it != qrRemainderMap.end()) {
        bits = it->second.remainderBits;
    }
    return bits;
}

vector<vector<Module>> QRCode::setMatrixPattern(int version, int rowStart, int colStart, vector<vector<int>> pattern, vector<vector<Module>> matrix){
    int size = this->getModule(version);
    for (int r = 0; r < pattern.size(); ++r) {
        for (int c = 0; c < pattern[r].size(); ++c) {
            int targetRow = rowStart + r;
            int targetCol = colStart + c;
            if (targetRow < size && targetCol < size) {
                matrix[targetRow][targetCol].value = pattern[r][c];
                matrix[targetRow][targetCol].status = RESERVED;
            }
        }
    }
    return matrix;
}

int QRCode::getModule(int version){
    return ((version - 1) * 4) + 21;
}

void QRCode::printMatrix(int version, vector<vector<Module>> matrix) {
    int size = this->getModule(version);
    const int QUIET_ZONE = 4;
    cout << "\n--- SCANNABLE QR MATRIX ---\n\n";
    
    int totalExtendedWidth = size + (2 * QUIET_ZONE);
    
    for (int q = 0; q < QUIET_ZONE; ++q) {
        for (int w = 0; w < totalExtendedWidth; ++w) {
            cout << "  ";
        }
        cout << "\n";
    }
    
    for (int r = 0; r < size; ++r) {
        for (int q = 0; q < QUIET_ZONE; ++q) cout << "  "; 
        
        for (int c = 0; c < size; ++c) {
            if (matrix[r][c].value == 1) {
                cout << "██";
            } else {
                cout << "  "; 
            }
        }
        
        for (int q = 0; q < QUIET_ZONE; ++q) cout << "  ";
        cout << "\n";
    }
    
    for (int q = 0; q < QUIET_ZONE; ++q) {
        for (int w = 0; w < totalExtendedWidth; ++w) {
            cout << "  ";
        }
        cout << "\n";
    }
    
    cout << "\n---------------------------\n";
}

int QRCode::calculatePenalty(int version, vector<vector<Module>> matrix){
    int penalty = 0;
    int size = this->getModule(version);
    for (int r = 0; r < size; ++r) {
        int rCount = 1, cCount = 1;
        for (int c = 1; c < size; ++c) {
            if (matrix[r][c].value == matrix[r][c-1].value) { rCount++; } else { if (rCount >= 5) penalty += (3 + (rCount - 5)); rCount = 1; }
            if (matrix[c][r].value == matrix[c-1][r].value) { cCount++; } else { if (cCount >= 5) penalty += (3 + (cCount - 5)); cCount = 1; }
        }
        if (rCount >= 5) penalty += (3 + (rCount - 5));
        if (cCount >= 5) penalty += (3 + (cCount - 5));
    }

    for (int r = 0; r < size - 1; ++r) {
        for (int c = 0; c < size - 1; ++c) {
            int val = matrix[r][c].value;
            if (matrix[r+1][c].value == val && matrix[r][c+1].value == val && matrix[r+1][c+1].value == val) {
                penalty += 3;
            }
        }
    }

    vector<int> p1 = {1,0,1,1,1,0,1,0,0,0,0};
    vector<int> p2 = {0,0,0,0,1,0,1,1,1,0,1};
    for (int r = 0; r < size; ++r) {
        for (int c = 0; c <= size - 11; ++c) {
            bool matchRow1 = true, matchRow2 = true, matchCol1 = true, matchCol2 = true;
            for (int i = 0; i < 11; ++i) {
                if (matrix[r][c+i].value != p1[i]) matchRow1 = false;
                if (matrix[r][c+i].value != p2[i]) matchRow2 = false;
                if (matrix[c+i][r].value != p1[i]) matchCol1 = false;
                if (matrix[c+i][r].value != p2[i]) matchCol2 = false;
            }
            if (matchRow1 || matchRow2) penalty += 40;
            if (matchCol1 || matchCol2) penalty += 40;
        }
    }

    int darkModules = 0;
    for (int r = 0; r < size; ++r) {
        for (int c = 0; c < size; ++c) { if (matrix[r][c].value == 1) darkModules++; }
    }
    double percentage = (double)darkModules / (size * size) * 100;
    int dev = abs((int)percentage - 50) / 5;
    penalty += dev * 10;

    return penalty;
}

void QRCode::generateImage(vector<vector<Module>> matrix,
                           string filename)
{
    const int moduleSize = 10;      // pixels per QR module
    const int quietZone = 4;        // required by QR spec

    int qrSize = matrix.size();
    int imageSize = (qrSize + quietZone * 2) * moduleSize;

    ofstream out(filename, ios::binary);

    out << "P5\n";
    out << imageSize << " " << imageSize << "\n";
    out << "255\n";

    for (int y = 0; y < imageSize; y++) {

        int qrRow = y / moduleSize - quietZone;

        for (int x = 0; x < imageSize; x++) {

            int qrCol = x / moduleSize - quietZone;

            unsigned char pixel = 255; // white

            if (qrRow >= 0 && qrRow < qrSize &&
                qrCol >= 0 && qrCol < qrSize)
            {
                pixel = matrix[qrRow][qrCol].value ? 0 : 255;
            }

            out.write(reinterpret_cast<char*>(&pixel),1);
        }
    }

    out.close();
    cout << "Successfully saved PGM: " << filename << " (" << imageSize << "x" << imageSize << " px)\n";
}

void QRCode::generatePNG(const vector<vector<Module>>& matrix, const string& filename, int scale, int quietZone) {
    int qrSize = matrix.size();
    int imgSize = (qrSize + 2 * quietZone) * scale;
    vector<unsigned char> imgData(imgSize * imgSize * 4);

    for (int y = 0; y < imgSize; ++y) {
        int r = (y / scale) - quietZone;
        for (int x = 0; x < imgSize; ++x) {
            int c = (x / scale) - quietZone;
            unsigned char color = 255;
            if (r >= 0 && r < qrSize && c >= 0 && c < qrSize) {
                color = matrix[r][c].value ? 0 : 255;
            }
            int idx = (y * imgSize + x) * 4;
            imgData[idx + 0] = color;
            imgData[idx + 1] = color;
            imgData[idx + 2] = color;
            imgData[idx + 3] = 255; // Alpha
        }
    }
    unsigned error = lodepng::encode(filename, imgData, imgSize, imgSize);
    if (error) {
        cerr << "PNG Encoder Error " << error << ": " << lodepng_error_text(error) << "\n";
    } else {
        cout << "Successfully saved PNG: " << filename << " (" << imgSize << "x" << imgSize << " px)\n";
    }
}

void QRCode::generateBMP(const vector<vector<Module>>& matrix, const string& filename, int scale, int quietZone) {
    int qrSize = matrix.size();
    int imgSize = (qrSize + 2 * quietZone) * scale;
    int rowBytes = imgSize * 3;
    int padding = (4 - (rowBytes % 4)) % 4;
    int stride = rowBytes + padding;
    uint32_t dataSize = stride * imgSize;
    uint32_t fileSize = 54 + dataSize;

    ofstream out(filename, ios::binary);
    if (!out.is_open()) {
        cerr << "Could not open " << filename << " for writing\n";
        return;
    }

    uint8_t fileHeader[14] = {
        'B', 'M',
        (uint8_t)(fileSize & 0xFF), (uint8_t)((fileSize >> 8) & 0xFF),
        (uint8_t)((fileSize >> 16) & 0xFF), (uint8_t)((fileSize >> 24) & 0xFF),
        0, 0, 0, 0,
        54, 0, 0, 0
    };
    out.write((char*)fileHeader, 14);

    uint8_t dibHeader[40] = {0};
    dibHeader[0] = 40; // biSize
    dibHeader[4] = (uint8_t)(imgSize & 0xFF);
    dibHeader[5] = (uint8_t)((imgSize >> 8) & 0xFF);
    dibHeader[6] = (uint8_t)((imgSize >> 16) & 0xFF);
    dibHeader[7] = (uint8_t)((imgSize >> 24) & 0xFF);
    dibHeader[8] = (uint8_t)(imgSize & 0xFF);
    dibHeader[9] = (uint8_t)((imgSize >> 8) & 0xFF);
    dibHeader[10] = (uint8_t)((imgSize >> 16) & 0xFF);
    dibHeader[11] = (uint8_t)((imgSize >> 24) & 0xFF);
    dibHeader[12] = 1; // biPlanes
    dibHeader[14] = 24; // biBitCount
    dibHeader[20] = (uint8_t)(dataSize & 0xFF);
    dibHeader[21] = (uint8_t)((dataSize >> 8) & 0xFF);
    dibHeader[22] = (uint8_t)((dataSize >> 16) & 0xFF);
    dibHeader[23] = (uint8_t)((dataSize >> 24) & 0xFF);

    out.write((char*)dibHeader, 40);

    vector<uint8_t> padBytes(padding, 0);
    for (int y = imgSize - 1; y >= 0; --y) {
        int r = (y / scale) - quietZone;
        for (int x = 0; x < imgSize; ++x) {
            int c = (x / scale) - quietZone;
            uint8_t color = 255;
            if (r >= 0 && r < qrSize && c >= 0 && c < qrSize) {
                color = matrix[r][c].value ? 0 : 255;
            }
            uint8_t bgr[3] = {color, color, color};
            out.write((char*)bgr, 3);
        }
        if (padding > 0) {
            out.write((char*)padBytes.data(), padding);
        }
    }
    out.close();
    cout << "Successfully saved BMP: " << filename << " (" << imgSize << "x" << imgSize << " px)\n";
}
