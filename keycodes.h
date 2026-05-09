#import <Keyboard.h>

const char keymap[] = {
    '.', ',', '?', '!', '\'', '\"', '(', ')', '@', '/', ':', '_', '-', '+',
    '&', '%', '*', '=', '<', '>', '$',

    'A','B','C',
    'D','E','F',
    'G','H','I',
    'J','K','L',
    'M','N','O',
    'P','Q','R','S',
    'T','U','V',
    'W','X','Y','Z',
};

const char gameingKeymap[] = {
    'q', 'w', 'e',
    'a', 's', 'd',
    'z', 'x', 'c',
    KEY_ESC, KEY_LEFT_CTRL, 0x0,
    /* */ ' ' /* */
};

const char numbermap[10] = {
    '1', '2', '3', '4', '5', '6', '7', '8', '9', '0',
};

const int keyOffset[9] = {
    0,
    21,
    24,
    27,
    30,
    33,
    36,
    40,
    43,
};

const int keyLength[9] = {
    21,
    3,
    3,
    3,
    3,
    3,
    4,
    3,
    4,
};
