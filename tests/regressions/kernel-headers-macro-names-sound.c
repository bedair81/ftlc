// A struct that the program names only by a macro of <sound/asound.h> is complete.
#include <sound/asound.h>
#include <sys/ioctl.h>
struct __snd_pcm_mmap_status status;
struct __snd_pcm_mmap_control control;
struct __snd_timespec stamp;
int main(void) {
    return _IOC_SIZE(__SNDRV_PCM_IOCTL_SYNC_PTR) != sizeof(struct __snd_pcm_sync_ptr) || sizeof status != 56
        || sizeof control != 16 || sizeof stamp != 16;
}
