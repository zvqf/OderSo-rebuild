// 0x974c38: keyboard, 0x974c50: mouse (from -100), 0x974c68: controller (from -52)
constexpr const char* keyboardNames[] = {
    "Unknown", "LBUTTON", "RBUTTON", "CANCEL", "MBUTTON", "XBUTTON1", "XBUTTON2", "Unknown", "BACK", "TAB", "Unknown", "Unknown",
    "CLEAR", "RETURN", "Unknown", "Unknown", "Shift", "CTRL", "MENU", "PAUSE", "CAPITAL", "HANGUL", "IME_ON", "JUNJA",
    "FINAL", "KANJI", "IME_OFF", "ESCAPE", "CONVERT", "NONCONVERT", "ACCEPT", "MODECHANGE", "SPACE", "PRIOR", "NEXT", "END",
    "HOME", "LEFT", "UP", "RIGHT", "DOWN", "SELECT", "PRINT", "EXECUTE", "SNAPSHOT", "INSERT", "DELETE", "HELP",
    "0", "1", "2", "3", "4", "5", "6", "7", "8", "9", "Unknown", "Unknown",
    "Unknown", "Unknown", "Unknown", "Unknown", "Unknown", "A", "B", "C", "D", "E", "F", "G",
    "H", "I", "J", "K", "L", "M", "N", "O", "P", "Q", "R", "S",
    "T", "U", "V", "W", "X", "Y", "Z", "LWIN", "RWIN", "APPS", "Unknown", "SLEEP",
    "NUMPAD0", "NUMPAD1", "NUMPAD2", "NUMPAD3", "NUMPAD4", "NUMPAD5", "NUMPAD6", "NUMPAD7", "NUMPAD8", "NUMPAD9", "MULTIPLY", "ADD",
    "SEPARATOR", "SUBTRACT", "DECIMAL", "DIVIDE", "F1", "F2", "F3", "F4", "F5", "F6", "F7", "F8",
    "F9", "F10", "F11", "F12", "F13", "F14", "F15", "F16", "F17", "F18", "F19", "F20",
    "F21", "F22", "F23", "F24", "NAVIGATION_VIEW", "NAVIGATION_MENU", "NAVIGATION_UP", "NAVIGATION_DOWN", "NAVIGATION_LEFT", "NAVIGATION_RIGHT", "NAVIGATION_ACCEPT", "NAVIGATION_CANCEL",
    "NUMLOCK", "SCROLL", "OEM_NEC_EQUAL", "OEM_FJ_MASSHOU", "OEM_FJ_TOUROKU", "OEM_FJ_LOYA", "OEM_FJ_ROYA", "Unknown", "Unknown", "Unknown", "Unknown", "Unknown",
    "Unknown", "Unknown", "Unknown", "Unknown", "LSHIFT", "RSHIFT", "LCONTROL", "RCONTROL", "LMENU", "RMENU", "BROWSER_BACK", "BROWSER_FORWARD",
    "BROWSER_REFRESH", "BROWSER_STOP", "BROWSER_SEARCH", "BROWSER_FAVORITES", "BROWSER_HOME", "VOLUME_MUTE", "VOLUME_DOWN", "VOLUME_UP", "MEDIA_NEXT_TRACK", "MEDIA_PREV_TRACK", "MEDIA_STOP", "MEDIA_PLAY_PAUSE",
    "LAUNCH_MAIL", "LAUNCH_MEDIA_SELECT", "LAUNCH_APP1", "LAUNCH_APP2", "Unknown", "Unknown", "OEM_1", "OEM_PLUS", "OEM_COMMA", "OEM_MINUS", "OEM_PERIOD", "OEM_2",
    "OEM_3", "Unknown", "Unknown", "GAMEPAD_A", "GAMEPAD_B", "GAMEPAD_X", "GAMEPAD_Y", "GAMEPAD_RIGHT_SHOULDER", "GAMEPAD_LEFT_SHOULDER", "GAMEPAD_LEFT_TRIGGER", "GAMEPAD_RIGHT_TRIGGER", "GAMEPAD_DPAD_UP",
    "GAMEPAD_DPAD_DOWN", "GAMEPAD_DPAD_LEFT", "GAMEPAD_DPAD_RIGHT", "GAMEPAD_MENU", "GAMEPAD_VIEW", "GAMEPAD_LEFT_THUMBSTICK_BUTTON", "GAMEPAD_RIGHT_THUMBSTICK_BUTTON", "GAMEPAD_LEFT_THUMBSTICK_UP", "GAMEPAD_LEFT_THUMBSTICK_DOWN", "GAMEPAD_LEFT_THUMBSTICK_RIGHT", "GAMEPAD_LEFT_THUMBSTICK_LEFT", "GAMEPAD_RIGHT_THUMBSTICK_UP",
    "GAMEPAD_RIGHT_THUMBSTICK_DOWN", "GAMEPAD_RIGHT_THUMBSTICK_RIGHT", "GAMEPAD_RIGHT_THUMBSTICK_LEFT", "OEM_4", "OEM_5", "OEM_6", "OEM_7", "OEM_8", "Unknown", "OEM_AX", "OEM_102", "ICO_HELP",
    "ICO_00", "PROCESSKEY", "ICO_CLEAR", "PACKET", "Unknown", "OEM_RESET", "OEM_JUMP", "OEM_PA1", "OEM_PA2", "OEM_PA3", "OEM_WSCTRL", "OEM_CUSEL",
    "OEM_ATTN", "OEM_FINISH", "OEM_COPY", "OEM_AUTO", "OEM_ENLW", "OEM_BACKTAB", "ATTN", "CRSEL", "EXSEL", "EREOF", "PLAY", "ZOOM",
    "NONAME", "PA1", "OEM_CLEAR", "Unknown",
};
constexpr const char* mouseNames[] = {
    "Mouse Left", "Mouse Right", "Mouse Middle", "Mouse 5", "Mouse 6",
};
constexpr const char* controllerNames[] = {
    "Controller Trigger Left", "Controller Trigger Right", "Controller A", "Controller B", "Controller X", "Controller Y",
    "Controller Dpad Up", "Controller Dpad Down", "Controller Dpad Left", "Controller Dpad Right", "Controller Stick Left", "Controller Stick Right",
    "Controller Left", "Controller Right", "Controller Select", "Controller Start",
};
