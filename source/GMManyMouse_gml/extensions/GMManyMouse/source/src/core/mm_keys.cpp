// Key codes of the systems -> GameMaker's vk codes (the Windows virtual keys GameMaker uses on every platform), and the
// text of a key on a US keyboard (Linux, where the backend can't ask the system for the layout).
#include "mm_core.h"

namespace mm {

int vk_from_hid(int u, int& loc) {
    loc = Standard;
    if (u >= 0x04 && u <= 0x1d) return 'A' + (u - 0x04);
    if (u >= 0x1e && u <= 0x26) return '1' + (u - 0x1e);
    if (u >= 0x3a && u <= 0x45) return 0x70 + (u - 0x3a);  // F1-F12
    if (u >= 0x68 && u <= 0x73) return 0x7c + (u - 0x68);  // F13-F24
    if (u >= 0x59 && u <= 0x61) {                           // keypad 1-9
        loc = Numpad;
        return 0x61 + (u - 0x59);
    }
    if (u >= 0xe0 && u <= 0xe7) {
        static const int mods[8] = {0xa2, 0xa0, 0xa4, 0x5b, 0xa3, 0xa1, 0xa5, 0x5c};
        loc = u < 0xe4 ? Left : Right;
        return mods[u - 0xe0];
    }
    switch (u) {
        case 0x27: return '0';
        case 0x28: return 13;
        case 0x29: return 27;
        case 0x2a: return 8;
        case 0x2b: return 9;
        case 0x2c: return 32;
        case 0x2d: return 0xbd;
        case 0x2e: return 0xbb;
        case 0x2f: return 0xdb;
        case 0x30: return 0xdd;
        case 0x31: return 0xdc;
        case 0x32: return 0xdc;  // the key beside Enter on ISO keyboards
        case 0x33: return 0xba;
        case 0x34: return 0xde;
        case 0x35: return 0xc0;
        case 0x36: return 0xbc;
        case 0x37: return 0xbe;
        case 0x38: return 0xbf;
        case 0x39: return 0x14;
        case 0x46: return 0x2c;
        case 0x47: return 0x91;
        case 0x48: return 0x13;
        case 0x49: return 0x2d;
        case 0x4a: return 0x24;
        case 0x4b: return 0x21;
        case 0x4c: return 0x2e;
        case 0x4d: return 0x23;
        case 0x4e: return 0x22;
        case 0x4f: return 0x27;
        case 0x50: return 0x25;
        case 0x51: return 0x28;
        case 0x52: return 0x26;
        case 0x53: return 0x90;
        case 0x64: return 0xe2;  // the extra key beside left Shift on ISO keyboards
        case 0x65: return 0x5d;
    }
    loc = Numpad;
    switch (u) {
        case 0x54: return 0x6f;
        case 0x55: return 0x6a;
        case 0x56: return 0x6d;
        case 0x57: return 0x6b;
        case 0x58: return 13;
        case 0x62: return 0x60;
        case 0x63: return 0x6e;
    }
    loc = Standard;
    return 0;
}

int vk_from_evdev(int c, int& loc) {
    loc = Standard;
    // the rows of letters, as the keys lie
    static const char row1[] = "QWERTYUIOP", row2[] = "ASDFGHJKL", row3[] = "ZXCVBNM";
    if (c >= 16 && c <= 25) return row1[c - 16];
    if (c >= 30 && c <= 38) return row2[c - 30];
    if (c >= 44 && c <= 50) return row3[c - 44];
    if (c >= 2 && c <= 10) return '1' + (c - 2);
    if (c >= 59 && c <= 68) return 0x70 + (c - 59);    // F1-F10
    if (c >= 183 && c <= 194) return 0x7c + (c - 183);  // F13-F24
    switch (c) {
        case 1: return 27;
        case 11: return '0';
        case 12: return 0xbd;
        case 13: return 0xbb;
        case 14: return 8;
        case 15: return 9;
        case 26: return 0xdb;
        case 27: return 0xdd;
        case 28: return 13;
        case 39: return 0xba;
        case 40: return 0xde;
        case 41: return 0xc0;
        case 43: return 0xdc;
        case 51: return 0xbc;
        case 52: return 0xbe;
        case 53: return 0xbf;
        case 57: return 32;
        case 58: return 0x14;
        case 69: return 0x90;
        case 70: return 0x91;
        case 86: return 0xe2;
        case 87: return 0x7a;
        case 88: return 0x7b;
        case 99: return 0x2c;
        case 102: return 0x24;
        case 103: return 0x26;
        case 104: return 0x21;
        case 105: return 0x25;
        case 106: return 0x27;
        case 107: return 0x23;
        case 108: return 0x28;
        case 109: return 0x22;
        case 110: return 0x2d;
        case 111: return 0x2e;
        case 119: return 0x13;
        case 127: return 0x5d;
    }
    switch (c) {
        case 29: loc = Left; return 0xa2;
        case 42: loc = Left; return 0xa0;
        case 56: loc = Left; return 0xa4;
        case 125: loc = Left; return 0x5b;
        case 97: loc = Right; return 0xa3;
        case 54: loc = Right; return 0xa1;
        case 100: loc = Right; return 0xa5;
        case 126: loc = Right; return 0x5c;
    }
    loc = Numpad;
    switch (c) {
        case 55: return 0x6a;
        case 71: return 0x67;
        case 72: return 0x68;
        case 73: return 0x69;
        case 74: return 0x6d;
        case 75: return 0x64;
        case 76: return 0x65;
        case 77: return 0x66;
        case 78: return 0x6b;
        case 79: return 0x61;
        case 80: return 0x62;
        case 81: return 0x63;
        case 82: return 0x60;
        case 83: return 0x6e;
        case 96: return 13;
        case 98: return 0x6f;
    }
    loc = Standard;
    return 0;
}

std::string us_text(int vk, int loc, const Mods& m) {
    if (m.ctrl || m.alt || m.meta) return "";
    if (vk >= 'A' && vk <= 'Z') return std::string(1, (char)((m.shift != m.caps) ? vk : vk + 32));
    if (loc == Numpad) {
        if (vk >= 0x60 && vk <= 0x69) return std::string(1, (char)('0' + vk - 0x60));
        switch (vk) {
            case 0x6a: return "*";
            case 0x6b: return "+";
            case 0x6d: return "-";
            case 0x6e: return ".";
            case 0x6f: return "/";
        }
        return "";
    }
    if (vk >= '0' && vk <= '9') {
        static const char shifted[] = ")!@#$%^&*(";
        return std::string(1, m.shift ? shifted[vk - '0'] : (char)vk);
    }
    const char* pair = nullptr;
    switch (vk) {
        case 32: return " ";
        case 0xbd: pair = "-_"; break;
        case 0xbb: pair = "=+"; break;
        case 0xdb: pair = "[{"; break;
        case 0xdd: pair = "]}"; break;
        case 0xdc: pair = "\\|"; break;
        case 0xe2: pair = "\\|"; break;
        case 0xba: pair = ";:"; break;
        case 0xde: pair = "'\""; break;
        case 0xc0: pair = "`~"; break;
        case 0xbc: pair = ",<"; break;
        case 0xbe: pair = ".>"; break;
        case 0xbf: pair = "/?"; break;
    }
    return pair ? std::string(1, pair[m.shift ? 1 : 0]) : std::string();
}

std::string utf8(uint32_t cp) {
    std::string s;
    if (cp < 0x80) {
        s += (char)cp;
    } else if (cp < 0x800) {
        s += (char)(0xc0 | (cp >> 6));
        s += (char)(0x80 | (cp & 0x3f));
    } else if (cp < 0x10000) {
        s += (char)(0xe0 | (cp >> 12));
        s += (char)(0x80 | ((cp >> 6) & 0x3f));
        s += (char)(0x80 | (cp & 0x3f));
    } else if (cp < 0x110000) {
        s += (char)(0xf0 | (cp >> 18));
        s += (char)(0x80 | ((cp >> 12) & 0x3f));
        s += (char)(0x80 | ((cp >> 6) & 0x3f));
        s += (char)(0x80 | (cp & 0x3f));
    }
    return s;
}

}  // namespace mm
