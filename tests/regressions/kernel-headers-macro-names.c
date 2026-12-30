// A struct that the program names only by a macro of the header is complete.
#include <linux/fs.h>
#include <sys/ioctl.h>
struct fscrypt_policy policy = {0};
int main(void) { return sizeof policy != 12 || _IOC_SIZE(FS_IOC_SET_ENCRYPTION_POLICY) != 12; }
