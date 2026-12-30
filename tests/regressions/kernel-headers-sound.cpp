// The names, structs and macros of <sound/asound.h>.
#include <sound/asound.h>
#include <stddef.h>
#include <string.h>
#include <sys/ioctl.h>
#include <type_traits>

#if !__has_include(<sound/asound.h>) || !defined(SNDRV_PCM_IOCTL_INFO) || !defined(SNDRV_CTL_NAME_NONE)
#error the header or one of its names is not found
#endif

static_assert(sizeof(snd_pcm_info) == 288 && offsetof(snd_pcm_info, id) == 16 && sizeof(snd_ctl_card_info) == 376);
static_assert(sizeof(snd_pcm_hw_params) == 608 && offsetof(snd_pcm_hw_params, rmask) == 512
              && offsetof(snd_pcm_hw_params, fifo_size) == 536 && sizeof(snd_pcm_sw_params) == 136
              && sizeof(snd_mask) == 32 && sizeof(snd_interval) == 12);
static_assert(sizeof(snd_pcm_status) == 152 && sizeof(snd_pcm_sync_ptr) == 136 && sizeof(snd_xferi) == 24
              && sizeof(snd_ctl_elem_id) == 64 && sizeof(snd_ctl_elem_info) == 272
              && sizeof(snd_ctl_elem_value) == 1224 && sizeof(snd_timer_tread) == 32);
static_assert(SNDRV_PCM_IOCTL_INFO == 0x81204101 && SNDRV_PCM_IOCTL_HW_PARAMS == 0xc2604111
              && SNDRV_PCM_IOCTL_WRITEI_FRAMES == 0x40184150 && SNDRV_CTL_IOCTL_CARD_INFO == 0x81785501
              && SNDRV_CTL_IOCTL_ELEM_READ == 0xc4c85512 && SNDRV_PCM_IOCTL_DROP == 0x4143);
static_assert(sizeof(__snd_pcm_sync_ptr) == 136 && sizeof(__snd_timespec) == 16
              && __SNDRV_PCM_IOCTL_SYNC_PTR == SNDRV_PCM_IOCTL_SYNC_PTR
              && __SNDRV_PCM_IOCTL_SYNC_PTR64 == SNDRV_PCM_IOCTL_SYNC_PTR);
static_assert(std::is_same_v<snd_pcm_state_t, int> && std::is_same_v<snd_pcm_uframes_t, unsigned long>);
static_assert(SNDRV_PCM_STATE_XRUN == 4 && SNDRV_PCM_FORMAT_S16_LE == 2 && SNDRV_PCM_FORMAT_DSD_U32_BE == 52
              && SNDRV_PCM_HW_PARAM_RATE == 11 && SNDRV_PCM_STREAM_CAPTURE == 1 && SNDRV_PCM_INFO_MMAP == 1
              && SNDRV_CTL_ELEM_TYPE_INTEGER == 2 && SNDRV_CTL_POWER_D3hot == 0x300);
static_assert(SNDRV_PROTOCOL_MAJOR(SNDRV_PROTOCOL_VERSION(2, 1, 3)) == 2
              && SNDRV_PROTOCOL_INCOMPATIBLE(SNDRV_PROTOCOL_VERSION(2, 1, 3), SNDRV_PROTOCOL_VERSION(2, 0, 3))
              && !SNDRV_PROTOCOL_INCOMPATIBLE(SNDRV_PROTOCOL_VERSION(2, 1, 3), SNDRV_PROTOCOL_VERSION(2, 1, 9)));

int main() {
    snd_ctl_elem_value value{};
    value.id.numid = 5, value.value.integer.value[1] = 9;
    snd_pcm_hw_params params{};
    params.masks[SNDRV_PCM_HW_PARAM_FORMAT - SNDRV_PCM_HW_PARAM_FIRST_MASK].bits[0] = 1u << SNDRV_PCM_FORMAT_S16_LE;
    return strcmp(SNDRV_CTL_NAME_IEC958("", PLAYBACK, SWITCH), "IEC958 Playback Switch") != 0
        || value.value.integer.value[1] != 9 || params.masks[1].bits[0] != 4;
}
