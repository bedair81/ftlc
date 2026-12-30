#include <sys/msg.h>
// <sys/msg.h> has a macro msg_cbytes.
#include <asm/msgbuf.h>
int main(void) {
    struct msqid64_ds queue = {.msg_cbytes = 3};
    return queue.msg_cbytes != 3;
}
