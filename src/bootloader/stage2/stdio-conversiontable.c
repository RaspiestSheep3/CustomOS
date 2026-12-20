#include "stdio-conversiontable.h"
//Keyboard Scan Code Set 1 => ASCII conversion table
//Note - ANYTHING > 127 is being mapped to custom stuff - see the wiki
//Note - Can do [char] - 0x80 to get the pressed version if we get a released
//Note - All conversion is capitalised
//https://wiki.osdev.org/PS/2_Keyboard
//Stuff beyond 0xD8 not supported - TODO? - add support
const char SCAN_CODE_1_ASCII_CONVERSION_TABLE_QWERTY[0x59] = {
        0,
        27,
        49,
        50,
        51,
        52,
        53,
        54,
        55,
        56,
        57,
        48,
        45,
        61,
        8,
        9,
        81,
        87,
        69,
        82,
        84,
        89,
        85,
        73,
        79,
        80,
        91,
        93,
        10,     //[ENTER] = \n
        128,    //Left control
        65,
        83,
        68,
        70,
        71,
        72,
        74,
        75,
        76,
        59,
        39,
        96,
        130,    //Left shift
        92,
        90,
        88,
        67,
        86,
        66,
        78,
        77,
        44,
        46,
        47,
        131,    //Right shift
        173,    //Keypad *
        132,    //Left alt
        32,
        134,    //Caps lock
        141,    //F1
        142,    //F2
        143,    //F3
        144,    //F4
        145,    //F5
        146,    //F6
        147,    //F7
        148,    //F8
        149,    //F9
        150,    //F10
        136,    //Num lock
        137,    //Scroll lock
        167,    //Keypad 7
        168,    //Keypad 8
        169,    //Keypad 9
        172,    //Keypad -
        164,    //Keypad 4
        165,    //Keypad 5
        166,    //Keypad 6
        171,    //Keypad +
        161,    //Keypad 1
        162,    //Keypad 2
        163,    //Keypad 3
        160,    //Keypad 0
        170,    //Keypad .
        0,
        0,
        0,
        151,    //F11
        152,    //F12
};

//This is a conversion table for my UK keyboard which activates upon pressing shift
const uint8_t SHIFT_KEY_UK_CONVERSION_TABLE[22][2] = {
	{'`', '¬'}, //TODO - FIX
	{'1', '!'},
	{'2', '"'},
	{'3', '£'}, //TODO - FIX
	{'4', '$'},
	{'5', '%'},
	{'6', '^'},
	{'7', '&'},
	{'8', '*'},
	{'9', '('},
	{'0', ')'},
	{'-', '_'},
	{'=', '+'},
	{'[', '{'},
	{']', '}'},
	{';', ':'},
	{'\'', '@'},
	{'#', '~'},
	{'\\', '|'},
	{',', '<'},
	{'.', '>'},
	{'/', '?'}
};
