extern "C" {
int CompareInput(const char*, const char*, unsigned);
extern const int availableControls[];
const char* EventName(int value);
#ifdef RANGE_InputEventName
const char* EventName(int value) {
    switch (value) {
    case 0: return "IE_Tapped";
    case 1: return "IE_Held";
    case 2: return "IE_Pressed";
    case 3: return "IE_Released";
    case 4: return "IE_Poll";
    default: return "";
    }
}
#endif

const char* ValueName(int value);
#ifdef RANGE_InputValueName
const char* ValueName(int value) {
    switch (value) {
    case 0: return "VI_ValueX";
    case 1: return "VI_ValuePosX";
    case 2: return "VI_ValueNegX";
    case 3: return "VI_ValueY";
    case 4: return "VI_ValuePosY";
    case 5: return "VI_ValueNegY";
    default: return "";
    }
}
#endif

const char* PlayerName(int value);
#ifdef RANGE_InputPlayerName
const char* PlayerName(int value) {
    switch (value) {
    case 0: return "PlayerOne";
    case 1: return "PlayerTwo";
    case 2: return "PlayerThree";
    case 3: return "PlayerFour";
    case 4: return "PlayerAll";
    default: return "";
    }
}
#endif

const char* MappingName(int value);
#ifdef RANGE_InputMappingName
const char* MappingName(int value) {
    switch (value) {
    case 0: return "VM_1D";
    case 1: return "VM_2D_Independent";
    case 2: return "VM_2D_Circle";
    case 3: return "VM_Combo";
    default: return "";
    }
}
#endif

const char* ControlName(int value);
#ifdef RANGE_InputControlName
const char* ControlName(int value) {
    switch (value) {
    case 0x01000000: return "ID_Button";
    case 0x02000000: return "ID_Axis";
    case 0x04000000: return "ID_Keyboard";
    case 0x05000001: return "ID_Keyboard_ESCAPE";
    case 0x05000002: return "ID_Keyboard_1";
    case 0x05000003: return "ID_Keyboard_2";
    case 0x05000004: return "ID_Keyboard_3";
    case 0x05000005: return "ID_Keyboard_4";
    case 0x05000006: return "ID_Keyboard_5";
    case 0x05000007: return "ID_Keyboard_6";
    case 0x05000008: return "ID_Keyboard_7";
    case 0x05000009: return "ID_Keyboard_8";
    case 0x0500000A: return "ID_Keyboard_9";
    case 0x0500000B: return "ID_Keyboard_0";
    case 0x0500000C: return "ID_Keyboard_MINUS";
    case 0x0500000D: return "ID_Keyboard_EQUALS";
    case 0x0500000E: return "ID_Keyboard_BACK";
    case 0x0500000F: return "ID_Keyboard_TAB";
    case 0x05000010: return "ID_Keyboard_Q";
    case 0x05000011: return "ID_Keyboard_W";
    case 0x05000012: return "ID_Keyboard_E";
    case 0x05000013: return "ID_Keyboard_R";
    case 0x05000014: return "ID_Keyboard_T";
    case 0x05000015: return "ID_Keyboard_Y";
    case 0x05000016: return "ID_Keyboard_U";
    case 0x05000017: return "ID_Keyboard_I";
    case 0x05000018: return "ID_Keyboard_O";
    case 0x05000019: return "ID_Keyboard_P";
    case 0x0500001A: return "ID_Keyboard_LBRACKET";
    case 0x0500001B: return "ID_Keyboard_RBRACKET";
    case 0x0500001C: return "ID_Keyboard_RETURN";
    case 0x0500001D: return "ID_Keyboard_LCONTROL";
    case 0x0500001E: return "ID_Keyboard_A";
    case 0x0500001F: return "ID_Keyboard_S";
    case 0x05000020: return "ID_Keyboard_D";
    case 0x05000021: return "ID_Keyboard_F";
    case 0x05000022: return "ID_Keyboard_G";
    case 0x05000023: return "ID_Keyboard_H";
    case 0x05000024: return "ID_Keyboard_J";
    case 0x05000025: return "ID_Keyboard_K";
    case 0x05000026: return "ID_Keyboard_L";
    case 0x05000027: return "ID_Keyboard_SEMICOLON";
    case 0x05000028: return "ID_Keyboard_APOSTROPHE";
    case 0x05000029: return "ID_Keyboard_GRAVE";
    case 0x0500002A: return "ID_Keyboard_LSHIFT";
    case 0x0500002B: return "ID_Keyboard_BACKSLASH";
    case 0x0500002C: return "ID_Keyboard_Z";
    case 0x0500002D: return "ID_Keyboard_X";
    case 0x0500002E: return "ID_Keyboard_C";
    case 0x0500002F: return "ID_Keyboard_V";
    case 0x05000030: return "ID_Keyboard_B";
    case 0x05000031: return "ID_Keyboard_N";
    case 0x05000032: return "ID_Keyboard_M";
    case 0x05000033: return "ID_Keyboard_COMMA";
    case 0x05000034: return "ID_Keyboard_PERIOD";
    case 0x05000035: return "ID_Keyboard_SLASH";
    case 0x05000036: return "ID_Keyboard_RSHIFT";
    case 0x05000037: return "ID_Keyboard_MULTIPLY";
    case 0x05000038: return "ID_Keyboard_LMENU";
    case 0x05000039: return "ID_Keyboard_SPACE";
    case 0x0500003A: return "ID_Keyboard_CAPITAL";
    case 0x0500003B: return "ID_Keyboard_F1";
    case 0x0500003C: return "ID_Keyboard_F2";
    case 0x0500003D: return "ID_Keyboard_F3";
    case 0x0500003E: return "ID_Keyboard_F4";
    case 0x0500003F: return "ID_Keyboard_F5";
    case 0x05000040: return "ID_Keyboard_F6";
    case 0x05000041: return "ID_Keyboard_F7";
    case 0x05000042: return "ID_Keyboard_F8";
    case 0x05000043: return "ID_Keyboard_F9";
    case 0x05000044: return "ID_Keyboard_F10";
    case 0x05000045: return "ID_Keyboard_NUMLOCK";
    case 0x05000046: return "ID_Keyboard_SCROLL";
    case 0x05000047: return "ID_Keyboard_NUMPAD7";
    case 0x05000048: return "ID_Keyboard_NUMPAD8";
    case 0x05000049: return "ID_Keyboard_NUMPAD9";
    case 0x0500004A: return "ID_Keyboard_SUBTRACT";
    case 0x0500004B: return "ID_Keyboard_NUMPAD4";
    case 0x0500004C: return "ID_Keyboard_NUMPAD5";
    case 0x0500004D: return "ID_Keyboard_NUMPAD6";
    case 0x0500004E: return "ID_Keyboard_ADD";
    case 0x0500004F: return "ID_Keyboard_NUMPAD1";
    case 0x05000050: return "ID_Keyboard_NUMPAD2";
    case 0x05000051: return "ID_Keyboard_NUMPAD3";
    case 0x05000052: return "ID_Keyboard_NUMPAD0";
    case 0x05000053: return "ID_Keyboard_DECIMAL";
    case 0x05000054: return "ID_Keyboard_OEM_102";
    case 0x05000055: return "ID_Keyboard_F11";
    case 0x05000056: return "ID_Keyboard_F12";
    case 0x05000057: return "ID_Keyboard_F13";
    case 0x05000058: return "ID_Keyboard_F14";
    case 0x05000059: return "ID_Keyboard_F15";
    case 0x0500005A: return "ID_Keyboard_KANA";
    case 0x0500005B: return "ID_Keyboard_ABNT_C1";
    case 0x0500005C: return "ID_Keyboard_CONVERT";
    case 0x0500005D: return "ID_Keyboard_NOCONVERT";
    case 0x0500005E: return "ID_Keyboard_YEN";
    case 0x0500005F: return "ID_Keyboard_ABNT_C2";
    case 0x05000060: return "ID_Keyboard_NUMPADEQUALS";
    case 0x05000061: return "ID_Keyboard_PREVTRACK";
    case 0x05000062: return "ID_Keyboard_AT";
    case 0x05000063: return "ID_Keyboard_COLON";
    case 0x05000064: return "ID_Keyboard_UNDERLINE";
    case 0x05000065: return "ID_Keyboard_KANJI";
    case 0x05000066: return "ID_Keyboard_STOP";
    case 0x05000067: return "ID_Keyboard_AX";
    case 0x05000068: return "ID_Keyboard_UNLABELED";
    case 0x05000069: return "ID_Keyboard_NEXTTRACK";
    case 0x0500006A: return "ID_Keyboard_NUMPADENTER";
    case 0x0500006B: return "ID_Keyboard_RCONTROL";
    case 0x0500006C: return "ID_Keyboard_MUTE";
    case 0x0500006D: return "ID_Keyboard_CALCULATOR";
    case 0x0500006E: return "ID_Keyboard_PLAYPAUSE";
    case 0x0500006F: return "ID_Keyboard_MEDIASTOP";
    case 0x05000070: return "ID_Keyboard_VOLUMEDOWN";
    case 0x05000071: return "ID_Keyboard_VOLUMEUP";
    case 0x05000072: return "ID_Keyboard_WEBHOME";
    case 0x05000073: return "ID_Keyboard_NUMPADCOMMA";
    case 0x05000074: return "ID_Keyboard_DIVIDE";
    case 0x05000075: return "ID_Keyboard_SYSRQ";
    case 0x05000076: return "ID_Keyboard_RMENU";
    case 0x05000077: return "ID_Keyboard_PAUSE";
    case 0x05000078: return "ID_Keyboard_HOME";
    case 0x05000079: return "ID_Keyboard_UP";
    case 0x0500007A: return "ID_Keyboard_PRIOR";
    case 0x0500007B: return "ID_Keyboard_LEFT";
    case 0x0500007C: return "ID_Keyboard_RIGHT";
    case 0x0500007D: return "ID_Keyboard_END";
    case 0x0500007E: return "ID_Keyboard_DOWN";
    case 0x0500007F: return "ID_Keyboard_NEXT";
    case 0x05000080: return "ID_Keyboard_INSERT";
    case 0x05000081: return "ID_Keyboard_DELETE";
    case 0x05000082: return "ID_Keyboard_LWIN";
    case 0x05000083: return "ID_Keyboard_RWIN";
    case 0x05000084: return "ID_Keyboard_APPS";
    case 0x05000085: return "ID_Keyboard_POWER";
    case 0x05000086: return "ID_Keyboard_SLEEP";
    case 0x05000087: return "ID_Keyboard_WAKE";
    case 0x05000088: return "ID_Keyboard_WEBSEARCH";
    case 0x05000089: return "ID_Keyboard_WEBFAVORITES";
    case 0x0500008A: return "ID_Keyboard_WEBREFRESH";
    case 0x0500008B: return "ID_Keyboard_WEBSTOP";
    case 0x0500008C: return "ID_Keyboard_WEBFORWARD";
    case 0x0500008D: return "ID_Keyboard_WEBBACK";
    case 0x0500008E: return "ID_Keyboard_MYCOMPUTER";
    case 0x0500008F: return "ID_Keyboard_MAIL";
    case 0x05000090: return "ID_Keyboard_MEDIASELECT";
    case 0x08000000: return "ID_Mouse";
    case 0x09000001: return "ID_MouseLButton";
    case 0x09000002: return "ID_MouseMButton";
    case 0x09000003: return "ID_MouseRButton";
    case 0x0A000006: return "ID_MouseAxisWheel";
    case 0x0A000007: return "ID_MouseAxisDeltaX";
    case 0x0A000008: return "ID_MouseAxisDeltaY";
    case 0x0A000009: return "ID_MouseAxisDeltaWheel";
    case 0x0A000010: return "ID_MouseAxisPosX";
    case 0x0A000011: return "ID_MouseAxisPosY";
    case 0x0A000012: return "ID_MouseAxisPosWheel";
    case 0x0A000013: return "ID_MouseInsideWindow";
    case 0x10000000: return "ID_Gamecube";
    case 0x11000001: return "ID_Gamecube_DPadUp";
    case 0x11000002: return "ID_Gamecube_DPadDown";
    case 0x11000003: return "ID_Gamecube_DPadLeft";
    case 0x11000004: return "ID_Gamecube_DPadRight";
    case 0x11000005: return "ID_Gamecube_LTrigger";
    case 0x11000006: return "ID_Gamecube_RTrigger";
    case 0x11000007: return "ID_Gamecube_A";
    case 0x11000008: return "ID_Gamecube_B";
    case 0x11000009: return "ID_Gamecube_X";
    case 0x11000010: return "ID_Gamecube_Y";
    case 0x11000011: return "ID_Gamecube_Start";
    case 0x11000012: return "ID_Gamecube_Z";
    case 0x12000013: return "ID_Gamecube_Axis_LeftH";
    case 0x12000014: return "ID_Gamecube_Axis_LeftV";
    case 0x12000015: return "ID_Gamecube_Axis_RightH";
    case 0x12000016: return "ID_Gamecube_Axis_RightV";
    case 0x20000000: return "ID_WiiController";
    case 0x21000001: return "ID_Wii_DPadUp";
    case 0x21000002: return "ID_Wii_DPadDown";
    case 0x21000003: return "ID_Wii_DPadLeft";
    case 0x21000004: return "ID_Wii_DPadRight";
    case 0x21000005: return "ID_Wii_A";
    case 0x21000006: return "ID_Wii_B";
    case 0x21000007: return "ID_Wii_Plus";
    case 0x21000008: return "ID_Wii_Minus";
    case 0x21000009: return "ID_Wii_Home";
    case 0x21000010: return "ID_Wii_One";
    case 0x21000011: return "ID_Wii_Two";
    case 0x21000012: return "ID_Wii_C";
    case 0x21000013: return "ID_Wii_Z";
    case 0x22000014: return "ID_Wii_Nunchuk_AxisH";
    case 0x22000015: return "ID_Wii_Nunchuk_AxisV";
    case 0x20000016: return "ID_Wii_Nunchuk_SteerX";
    case 0x20000017: return "ID_Wii_Nunchuk_SteerY";
    case 0x22000018: return "ID_Wii_Remote_SteerX";
    case 0x22000019: return "ID_Wii_Remote_SteerY";
    case 0x20000020: return "ID_Wii_Remote_ScreenX";
    case 0x20000021: return "ID_Wii_Remote_ScreenY";
    case 0x20000022: return "ID_Wii_Remote_On_Screen";
    case 0x22000023: return "ID_Wii_Remote_Distance";
    case 0x22000024: return "ID_Wii_Remote_Dist_Delta";
    case 0x40000000: return "ID_Gamepad";
    case 0x41000001: return "ID_Gamepad_LPadUp";
    case 0x41000002: return "ID_Gamepad_LPadDown";
    case 0x41000003: return "ID_Gamepad_LPadLeft";
    case 0x41000004: return "ID_Gamepad_LPadRight";
    case 0x41000005: return "ID_Gamepad_RPadUp";
    case 0x41000006: return "ID_Gamepad_RPadDown";
    case 0x41000007: return "ID_Gamepad_RPadLeft";
    case 0x41000008: return "ID_Gamepad_RPadRight";
    case 0x41000009: return "ID_Gamepad_L1";
    case 0x41000010: return "ID_Gamepad_L2";
    case 0x41000011: return "ID_Gamepad_R1";
    case 0x41000012: return "ID_Gamepad_R2";
    case 0x41000013: return "ID_Gamepad_A";
    case 0x41000014: return "ID_Gamepad_B";
    case 0x41000015: return "ID_Gamepad_Start";
    case 0x41000016: return "ID_Gamepad_Select";
    case 0x42000017: return "ID_Gamepad_Axis_LeftH";
    case 0x42000018: return "ID_Gamepad_Axis_LeftV";
    case 0x42000019: return "ID_Gamepad_Axis_RightH";
    case 0x42000020: return "ID_Gamepad_Axis_RightV";
    case 0x80000000: return "ID_WiiGesture";
    case 0xA0000023: return "ID_Wii_Gesture_Remote";
    case 0xA0000024: return "ID_Wii_Gesture_Nunchuk";
    default: return "";
    }
}
#endif

#ifdef RANGE_InputParseEvent
int ParseEvent(const char* text) {
    for (int i = 0; i < 5; ++i)
        if (CompareInput(EventName(i), text, 256) == 0) return i;
    return -1;
}
#endif

#ifdef RANGE_InputParsePlayer
int ParsePlayer(const char* text) {
    for (int i = 0; i < 5; ++i)
        if (CompareInput(PlayerName(i), text, 256) == 0) return i;
    return -1;
}
#endif

#ifdef RANGE_InputParseValue
int ParseValue(const char* text) {
    for (int i = 0; i < 6; ++i)
        if (CompareInput(ValueName(i), text, 256) == 0) return i;
    return -1;
}
#endif

#ifdef RANGE_InputParseMapping
int ParseMapping(const char* text) {
    for (int i = 0; i < 4; ++i)
        if (CompareInput(MappingName(i), text, 256) == 0) return i;
    return -1;
}
#endif

#ifdef RANGE_InputParseControl
int ParseControl(const char* text) {
    for (int i = 0; i < 225; ++i)
        if (CompareInput(ControlName(availableControls[i]), text, 256) == 0) return availableControls[i];
    return -1;
}
#endif

}
