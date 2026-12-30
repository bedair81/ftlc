// The names, structs and macros of <linux/videodev2.h> and <linux/v4l2-common.h>.
#include <linux/videodev2.h>
#include <stddef.h>
#include <sys/ioctl.h>

#if !__has_include(<linux/v4l2-common.h>) || !defined(VIDIOC_QUERYCAP) || !defined(V4L2_PIX_FMT_YUYV) \
    || !defined(V4L2_SEL_TGT_CROP) || !defined(_IOC_SIZEMASK) || !defined(timercmp)
#error a name is not visible to the preprocessor
#endif
#if defined(VIDIOC_S_CTRL) || defined(V4L2_CTRL_FLAG_DISABLED) || defined(V4L2_CID_PRIVATE_BASE) \
    || defined(V4L2_CTRL_ID2CLASS) || __has_include(<linux/videodev2.h>)
static int control = V4L2_CID_BRIGHTNESS;
#endif
#ifdef VIDIOC_S_DV_TIMINGS
static v4l2_dv_timings mode = V4L2_DV_BT_CEA_1280X720P60;
#endif
#ifdef V4L2_PIX_FMT_H264_SLICE
static v4l2_ctrl_h264_sps parameters;
#endif

static_assert(sizeof(v4l2_capability) == 104 && VIDIOC_QUERYCAP == 0x80685600 && sizeof(v4l2_format) == 208
              && offsetof(v4l2_format, fmt) == 8 && VIDIOC_G_FMT == 0xc0d05604 && VIDIOC_STREAMON == 0x40045612);
static_assert(sizeof(v4l2_buffer) == 88 && offsetof(v4l2_buffer, timestamp) == 24 && offsetof(v4l2_buffer, m) == 64
              && VIDIOC_DQBUF == 0xc0585611 && sizeof(v4l2_plane) == 64 && sizeof(v4l2_requestbuffers) == 20);
static_assert(sizeof(v4l2_ext_control) == 20 && offsetof(v4l2_ext_control, value64) == 12
              && sizeof(v4l2_ext_controls) == 32 && sizeof(v4l2_dv_timings) == 132 && sizeof(v4l2_event) == 136
              && sizeof(v4l2_querymenu) == 44);
static_assert(V4L2_PIX_FMT_YUYV == v4l2_fourcc('Y', 'U', 'Y', 'V') && V4L2_PIX_FMT_YUYV == 0x56595559
              && V4L2_BUF_TYPE_VIDEO_CAPTURE_MPLANE == 9 && V4L2_FIELD_NONE == 1 && V4L2_CAP_STREAMING == 0x04000000
              && V4L2_SEL_TGT_CROP_BOUNDS == 2);
constexpr unsigned bits(bool (*is)(unsigned)) {
    unsigned r = 0;
    for (unsigned k = 0; k < 16; ++k) r |= unsigned(is(k)) << k;
    return r;
}
#define BITS(macro) bits([](unsigned k) { return bool(macro(k)); })
static_assert(BITS(V4L2_TYPE_IS_OUTPUT) == 0x55a4 && BITS(V4L2_TYPE_IS_CAPTURE) == 0x2a5a
              && BITS(V4L2_TYPE_IS_VALID) == 0x7ffe && BITS(V4L2_TYPE_IS_MULTIPLANAR) == 0x600);
static_assert(BITS(V4L2_FIELD_HAS_TOP) == 0x374 && BITS(V4L2_FIELD_HAS_BOTTOM) == 0x378
              && BITS(V4L2_FIELD_HAS_BOTH) == 0x370 && BITS(V4L2_FIELD_HAS_T_OR_B) == 0x8c
              && BITS(V4L2_FIELD_IS_INTERLACED) == 0x310 && BITS(V4L2_FIELD_IS_SEQUENTIAL) == 0x60);
constexpr unsigned long long digits(int (*map)(int)) {
    unsigned long long r = 0;
    for (int k = 12; k >= 0; --k) r = r << 4 | unsigned(map(k));
    return r;
}
static_assert(digits([](int c) -> int { return V4L2_MAP_XFER_FUNC_DEFAULT(c); }) == 0x6513221111411
              && digits([](int c) -> int { return V4L2_MAP_YCBCR_ENC_DEFAULT(c); }) == 0x2161111112811
              && digits([](int c) -> int { return V4L2_MAP_QUANTIZATION_DEFAULT(0, c, 0); }) == 0x2222212222222
              && V4L2_MAP_QUANTIZATION_DEFAULT(1, V4L2_COLORSPACE_SRGB, 0) == V4L2_QUANTIZATION_FULL_RANGE);
static_assert(V4L2_MAP_COLORSPACE_DEFAULT(1, 0) == 1 && V4L2_MAP_COLORSPACE_DEFAULT(0, 1) == 3
              && V4L2_MAP_COLORSPACE_DEFAULT(0, 0) == 8 && V4L2_MPEG_VBI_IVTV_MAGIC0[3] == '0');
v4l2_tuner_type tuner = V4L2_TUNER_ADC;
v4l2_colorspace colors = V4L2_COLORSPACE_ADOBERGB;
v4l2_xfer_func transfer = V4L2_XFER_FUNC_ADOBERGB;

int main() {
    if (tuner != 4 || colors != 9 || transfer != 3) return 4;
    v4l2_bt_timings timings{};
    timings.width = 1920, timings.hfrontporch = 88, timings.hsync = 44, timings.hbackporch = 148;
    timings.height = 1080, timings.vfrontporch = 2, timings.vsync = 5, timings.vbackporch = 15;
    if (V4L2_DV_BT_FRAME_WIDTH(&timings) != 2200 || V4L2_DV_BT_FRAME_HEIGHT(&timings) != 1102) return 2;
    timings.interlaced = 1, timings.il_vsync = 5;
    if (V4L2_DV_BT_BLANKING_HEIGHT(&timings) != 27) return 3;
    v4l2_format format{};
    format.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
    format.fmt.pix.width = 640, format.fmt.pix.pixelformat = V4L2_PIX_FMT_MJPEG;
    return reinterpret_cast<unsigned*>(&format)[2] != 640 || reinterpret_cast<unsigned*>(&format)[4] != 0x47504a4d;
}
