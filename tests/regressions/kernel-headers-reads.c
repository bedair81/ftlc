// What a kernel header reads, and a program with its own copy of a header that FTLC provides.
#include <linux/if_tun.h>
#include <linux/taskstats.h>
#include <linux/wireless.h>
#include <sound/asound.h>
#include "linux/audit.h"

static int name(void) { return 7; }
static int (*const handlers[])(void) = {IW_HANDLER(0x8B01, name)};

int main(void) {
    struct sock_fprog program = {.len = 2};
    struct __kernel_timespec pause = {.tv_sec = 3};
    struct timespec now;
    unsigned* capabilities = calloc(2, sizeof *capabilities);
    if (!capabilities || clock_gettime(CLOCK_MONOTONIC, &now)) return 1;
    IW_EVENT_CAPA_SET_KERNEL(capabilities);
    if (capabilities[0] != 0x4000050 || capabilities[1] != 0x400 || handlers[1]() != 7) return 2;
    free(capabilities);
    enum audit_nlgrps group = AUDIT_NLGRP_OWN;
    struct audit_status status = {.own = 4};
    return program.len != 2 || pause.tv_sec != 3 || group != 9 || status.own != 4 || sizeof status != 1;
}
