#include <linux/joystick.h>

int main(void) {
    if (JSIOCSCORR != 0x40246A21 || JSIOCGCORR != 0x80246A22) return 1;
    if (EVIOCGABS(ABS_X) != 0x80184540 || EVIOCSABS(ABS_X) != 0x401845C0) return 2;
    return 0;
}
