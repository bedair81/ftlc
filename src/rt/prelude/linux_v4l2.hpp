// MIT License, see LICENSE
// Copyright (c) 2026 Rysana, Inc.

//@section-cr linux/videodev2.h
enum v4l2_field {
  V4L2_FIELD_ANY, V4L2_FIELD_NONE, V4L2_FIELD_TOP, V4L2_FIELD_BOTTOM, V4L2_FIELD_INTERLACED, V4L2_FIELD_SEQ_TB,
  V4L2_FIELD_SEQ_BT, V4L2_FIELD_ALTERNATE, V4L2_FIELD_INTERLACED_TB, V4L2_FIELD_INTERLACED_BT
};
enum v4l2_buf_type {
  V4L2_BUF_TYPE_VIDEO_CAPTURE = 1, V4L2_BUF_TYPE_VIDEO_OUTPUT, V4L2_BUF_TYPE_VIDEO_OVERLAY, V4L2_BUF_TYPE_VBI_CAPTURE,
  V4L2_BUF_TYPE_VBI_OUTPUT, V4L2_BUF_TYPE_SLICED_VBI_CAPTURE, V4L2_BUF_TYPE_SLICED_VBI_OUTPUT,
  V4L2_BUF_TYPE_VIDEO_OUTPUT_OVERLAY, V4L2_BUF_TYPE_VIDEO_CAPTURE_MPLANE, V4L2_BUF_TYPE_VIDEO_OUTPUT_MPLANE,
  V4L2_BUF_TYPE_SDR_CAPTURE, V4L2_BUF_TYPE_SDR_OUTPUT, V4L2_BUF_TYPE_META_CAPTURE, V4L2_BUF_TYPE_META_OUTPUT,
  V4L2_BUF_TYPE_PRIVATE = 128
};
enum v4l2_tuner_type {
  V4L2_TUNER_RADIO = 1, V4L2_TUNER_ANALOG_TV, V4L2_TUNER_DIGITAL_TV, V4L2_TUNER_SDR, V4L2_TUNER_RF
};
enum v4l2_memory { V4L2_MEMORY_MMAP = 1, V4L2_MEMORY_USERPTR, V4L2_MEMORY_OVERLAY, V4L2_MEMORY_DMABUF };
enum v4l2_colorspace {
  V4L2_COLORSPACE_DEFAULT, V4L2_COLORSPACE_SMPTE170M, V4L2_COLORSPACE_SMPTE240M, V4L2_COLORSPACE_REC709,
  V4L2_COLORSPACE_BT878, V4L2_COLORSPACE_470_SYSTEM_M, V4L2_COLORSPACE_470_SYSTEM_BG, V4L2_COLORSPACE_JPEG,
  V4L2_COLORSPACE_SRGB, V4L2_COLORSPACE_OPRGB, V4L2_COLORSPACE_BT2020, V4L2_COLORSPACE_RAW, V4L2_COLORSPACE_DCI_P3
};
enum v4l2_xfer_func {
  V4L2_XFER_FUNC_DEFAULT, V4L2_XFER_FUNC_709, V4L2_XFER_FUNC_SRGB, V4L2_XFER_FUNC_OPRGB, V4L2_XFER_FUNC_SMPTE240M,
  V4L2_XFER_FUNC_NONE, V4L2_XFER_FUNC_DCI_P3, V4L2_XFER_FUNC_SMPTE2084
};
enum v4l2_ycbcr_encoding {
  V4L2_YCBCR_ENC_DEFAULT, V4L2_YCBCR_ENC_601, V4L2_YCBCR_ENC_709, V4L2_YCBCR_ENC_XV601, V4L2_YCBCR_ENC_XV709,
  V4L2_YCBCR_ENC_SYCC, V4L2_YCBCR_ENC_BT2020, V4L2_YCBCR_ENC_BT2020_CONST_LUM, V4L2_YCBCR_ENC_SMPTE240M
};
enum v4l2_hsv_encoding { V4L2_HSV_ENC_180 = 128, V4L2_HSV_ENC_256 };
enum v4l2_quantization {
  V4L2_QUANTIZATION_DEFAULT, V4L2_QUANTIZATION_FULL_RANGE, V4L2_QUANTIZATION_LIM_RANGE
};
enum v4l2_priority {
  V4L2_PRIORITY_UNSET, V4L2_PRIORITY_BACKGROUND, V4L2_PRIORITY_INTERACTIVE, V4L2_PRIORITY_RECORD,
  V4L2_PRIORITY_DEFAULT = 2
};
struct v4l2_rect { __s32 left, top; __u32 width, height; };
struct v4l2_fract { __u32 numerator, denominator; };
struct v4l2_area { __u32 width, height; };
struct v4l2_capability {
  __u8 driver[16], card[32], bus_info[32];
  __u32 version, capabilities, device_caps, reserved[3];
};
struct v4l2_pix_format {
  __u32 width, height, pixelformat, field, bytesperline, sizeimage, colorspace, priv, flags;
  union { __u32 ycbcr_enc, hsv_enc; };
  __u32 quantization, xfer_func;
};
struct v4l2_fmtdesc {
  __u32 index, type, flags;
  __u8 description[32];
  __u32 pixelformat, mbus_code, reserved[3];
};
enum v4l2_frmsizetypes {
  V4L2_FRMSIZE_TYPE_DISCRETE = 1, V4L2_FRMSIZE_TYPE_CONTINUOUS, V4L2_FRMSIZE_TYPE_STEPWISE
};
struct v4l2_frmsize_discrete { __u32 width, height; };
struct v4l2_frmsize_stepwise {
  __u32 min_width, max_width, step_width, min_height, max_height, step_height;
};
struct v4l2_frmsizeenum {
  __u32 index, pixel_format, type;
  union { struct v4l2_frmsize_discrete discrete; struct v4l2_frmsize_stepwise stepwise; };
  __u32 reserved[2];
};
enum v4l2_frmivaltypes {
  V4L2_FRMIVAL_TYPE_DISCRETE = 1, V4L2_FRMIVAL_TYPE_CONTINUOUS, V4L2_FRMIVAL_TYPE_STEPWISE
};
struct v4l2_frmival_stepwise { struct v4l2_fract min, max, step; };
struct v4l2_frmivalenum {
  __u32 index, pixel_format, width, height, type;
  union { struct v4l2_fract discrete; struct v4l2_frmival_stepwise stepwise; };
  __u32 reserved[2];
};
struct v4l2_timecode { __u32 type, flags; __u8 frames, seconds, minutes, hours, userbits[4]; };
struct v4l2_jpegcompression {
  int quality, APPn, APP_len;
  char APP_data[60];
  int COM_len;
  char COM_data[60];
  __u32 jpeg_markers;
};
struct v4l2_requestbuffers { __u32 count, type, memory, capabilities; __u8 flags, reserved[3]; };
struct v4l2_plane {
  __u32 bytesused, length;
  union { __u32 mem_offset; unsigned long userptr; __s32 fd; } m;
  __u32 data_offset, reserved[11];
};
struct v4l2_buffer {
  __u32 index, type, bytesused, flags, field;
  struct timeval timestamp;
  struct v4l2_timecode timecode;
  __u32 sequence, memory;
  union { __u32 offset; unsigned long userptr; struct v4l2_plane* planes; __s32 fd; } m;
  __u32 length, reserved2;
  union { __s32 request_fd; __u32 reserved; };
};
struct v4l2_exportbuffer { __u32 type, index, plane, flags; __s32 fd; __u32 reserved[11]; };
struct v4l2_framebuffer {
  __u32 capability, flags;
  void* base;
  struct { __u32 width, height, pixelformat, field, bytesperline, sizeimage, colorspace, priv; } fmt;
};
struct v4l2_clip { struct v4l2_rect c; struct v4l2_clip* next; };
struct v4l2_window {
  struct v4l2_rect w;
  __u32 field, chromakey;
  struct v4l2_clip* clips;
  __u32 clipcount;
  void* bitmap;
  __u8 global_alpha;
};
struct v4l2_captureparm {
  __u32 capability, capturemode;
  struct v4l2_fract timeperframe;
  __u32 extendedmode, readbuffers, reserved[4];
};
struct v4l2_outputparm {
  __u32 capability, outputmode;
  struct v4l2_fract timeperframe;
  __u32 extendedmode, writebuffers, reserved[4];
};
struct v4l2_cropcap { __u32 type; struct v4l2_rect bounds, defrect; struct v4l2_fract pixelaspect; };
struct v4l2_crop { __u32 type; struct v4l2_rect c; };
struct v4l2_selection { __u32 type, target, flags; struct v4l2_rect r; __u32 reserved[9]; };
typedef __u64 v4l2_std_id;
struct v4l2_standard {
  __u32 index;
  v4l2_std_id id;
  __u8 name[24];
  struct v4l2_fract frameperiod;
  __u32 framelines, reserved[4];
};
struct v4l2_bt_timings {
  __ftl_packed __u32 width, height, interlaced, polarities;
  __u64 pixelclock;
  __u32 hfrontporch, hsync, hbackporch, vfrontporch, vsync, vbackporch, il_vfrontporch, il_vsync, il_vbackporch;
  __u32 standards, flags;
  struct v4l2_fract picture_aspect;
  __u8 cea861_vic, hdmi_vic, reserved[46];
};
struct v4l2_dv_timings {
  __ftl_packed __u32 type;
  union { struct v4l2_bt_timings bt; __u32 reserved[32]; };
};
struct v4l2_enum_dv_timings { __u32 index, pad, reserved[2]; struct v4l2_dv_timings timings; };
struct v4l2_bt_timings_cap {
  __ftl_packed __u32 min_width, max_width, min_height, max_height;
  __u64 min_pixelclock, max_pixelclock;
  __u32 standards, capabilities, reserved[16];
};
struct v4l2_dv_timings_cap {
  __u32 type, pad, reserved[2];
  union { struct v4l2_bt_timings_cap bt; __u32 raw_data[32]; };
};
struct v4l2_input {
  __u32 index;
  __u8 name[32];
  __u32 type, audioset, tuner;
  v4l2_std_id std;
  __u32 status, capabilities, reserved[3];
};
struct v4l2_output {
  __u32 index;
  __u8 name[32];
  __u32 type, audioset, modulator;
  v4l2_std_id std;
  __u32 capabilities, reserved[3];
};
struct v4l2_control { __u32 id; __s32 value; };
struct v4l2_ext_control {
  __ftl_packed __u32 id, size, reserved2[1];
  union {
    __ftl_packed __s32 value;
    __s64 value64;
    char* string;
    __u8* p_u8;
    __u16* p_u16;
    __u32* p_u32;
    __s32* p_s32;
    __s64* p_s64;
    struct v4l2_area* p_area;
    struct v4l2_rect* p_rect;
    struct v4l2_ctrl_h264_sps* p_h264_sps;
    struct v4l2_ctrl_h264_pps* p_h264_pps;
    struct v4l2_ctrl_h264_scaling_matrix* p_h264_scaling_matrix;
    struct v4l2_ctrl_h264_pred_weights* p_h264_pred_weights;
    struct v4l2_ctrl_h264_slice_params* p_h264_slice_params;
    struct v4l2_ctrl_h264_decode_params* p_h264_decode_params;
    struct v4l2_ctrl_fwht_params* p_fwht_params;
    struct v4l2_ctrl_vp8_frame* p_vp8_frame;
    struct v4l2_ctrl_mpeg2_sequence* p_mpeg2_sequence;
    struct v4l2_ctrl_mpeg2_picture* p_mpeg2_picture;
    struct v4l2_ctrl_mpeg2_quantisation* p_mpeg2_quantisation;
    struct v4l2_ctrl_vp9_compressed_hdr* p_vp9_compressed_hdr_probs;
    struct v4l2_ctrl_vp9_frame* p_vp9_frame;
    struct v4l2_ctrl_hevc_sps* p_hevc_sps;
    struct v4l2_ctrl_hevc_pps* p_hevc_pps;
    struct v4l2_ctrl_hevc_slice_params* p_hevc_slice_params;
    struct v4l2_ctrl_hevc_scaling_matrix* p_hevc_scaling_matrix;
    struct v4l2_ctrl_hevc_decode_params* p_hevc_decode_params;
    struct v4l2_ctrl_av1_sequence* p_av1_sequence;
    struct v4l2_ctrl_av1_tile_group_entry* p_av1_tile_group_entry;
    struct v4l2_ctrl_av1_frame* p_av1_frame;
    struct v4l2_ctrl_av1_film_grain* p_av1_film_grain;
    struct v4l2_ctrl_hdr10_cll_info* p_hdr10_cll_info;
    struct v4l2_ctrl_hdr10_mastering_display* p_hdr10_mastering_display;
    void* ptr;
  };
};
struct v4l2_ext_controls {
  union { __u32 ctrl_class, which; };
  __u32 count, error_idx;
  __s32 request_fd;
  __u32 reserved[1];
  struct v4l2_ext_control* controls;
};
enum v4l2_ctrl_type {
  V4L2_CTRL_TYPE_INTEGER = 1, V4L2_CTRL_TYPE_BOOLEAN, V4L2_CTRL_TYPE_MENU, V4L2_CTRL_TYPE_BUTTON,
  V4L2_CTRL_TYPE_INTEGER64, V4L2_CTRL_TYPE_CTRL_CLASS, V4L2_CTRL_TYPE_STRING, V4L2_CTRL_TYPE_BITMASK,
  V4L2_CTRL_TYPE_INTEGER_MENU, V4L2_CTRL_COMPOUND_TYPES = 256, V4L2_CTRL_TYPE_U8 = 256, V4L2_CTRL_TYPE_U16,
  V4L2_CTRL_TYPE_U32, V4L2_CTRL_TYPE_AREA = 262, V4L2_CTRL_TYPE_RECT, V4L2_CTRL_TYPE_HDR10_CLL_INFO = 272,
  V4L2_CTRL_TYPE_HDR10_MASTERING_DISPLAY, V4L2_CTRL_TYPE_H264_SPS = 512, V4L2_CTRL_TYPE_H264_PPS,
  V4L2_CTRL_TYPE_H264_SCALING_MATRIX, V4L2_CTRL_TYPE_H264_SLICE_PARAMS, V4L2_CTRL_TYPE_H264_DECODE_PARAMS,
  V4L2_CTRL_TYPE_H264_PRED_WEIGHTS, V4L2_CTRL_TYPE_FWHT_PARAMS = 544, V4L2_CTRL_TYPE_VP8_FRAME = 576,
  V4L2_CTRL_TYPE_MPEG2_QUANTISATION = 592, V4L2_CTRL_TYPE_MPEG2_SEQUENCE, V4L2_CTRL_TYPE_MPEG2_PICTURE,
  V4L2_CTRL_TYPE_VP9_COMPRESSED_HDR = 608, V4L2_CTRL_TYPE_VP9_FRAME, V4L2_CTRL_TYPE_HEVC_SPS = 624,
  V4L2_CTRL_TYPE_HEVC_PPS, V4L2_CTRL_TYPE_HEVC_SLICE_PARAMS, V4L2_CTRL_TYPE_HEVC_SCALING_MATRIX,
  V4L2_CTRL_TYPE_HEVC_DECODE_PARAMS, V4L2_CTRL_TYPE_HEVC_EXT_SPS_ST_RPS, V4L2_CTRL_TYPE_HEVC_EXT_SPS_LT_RPS,
  V4L2_CTRL_TYPE_AV1_SEQUENCE = 640, V4L2_CTRL_TYPE_AV1_TILE_GROUP_ENTRY, V4L2_CTRL_TYPE_AV1_FRAME,
  V4L2_CTRL_TYPE_AV1_FILM_GRAIN
};
struct v4l2_queryctrl {
  __u32 id, type;
  __u8 name[32];
  __s32 minimum, maximum, step, default_value;
  __u32 flags, reserved[2];
};
struct v4l2_query_ext_ctrl {
  __u32 id, type;
  char name[32];
  __s64 minimum, maximum;
  __u64 step;
  __s64 default_value;
  __u32 flags, elem_size, elems, nr_of_dims, dims[4], reserved[32];
};
struct v4l2_querymenu {
  __ftl_packed __u32 id, index;
  union { __u8 name[32]; __s64 value; };
  __u32 reserved;
};
struct v4l2_tuner {
  __u32 index;
  __u8 name[32];
  __u32 type, capability, rangelow, rangehigh, rxsubchans, audmode;
  __s32 signal, afc;
  __u32 reserved[4];
};
struct v4l2_modulator {
  __u32 index;
  __u8 name[32];
  __u32 capability, rangelow, rangehigh, txsubchans, type, reserved[3];
};
struct v4l2_frequency { __u32 tuner, type, frequency, reserved[8]; };
struct v4l2_frequency_band {
  __u32 tuner, type, index, capability, rangelow, rangehigh, modulation, reserved[9];
};
struct v4l2_hw_freq_seek {
  __u32 tuner, type, seek_upward, wrap_around, spacing, rangelow, rangehigh, reserved[5];
};
struct v4l2_rds_data { __ftl_packed __u8 lsb, msb, block; };
struct v4l2_audio { __u32 index; __u8 name[32]; __u32 capability, mode, reserved[2]; };
struct v4l2_audioout { __u32 index; __u8 name[32]; __u32 capability, mode, reserved[2]; };
struct v4l2_enc_idx_entry { __u64 offset, pts; __u32 length, flags, reserved[2]; };
struct v4l2_enc_idx { __u32 entries, entries_cap, reserved[4]; struct v4l2_enc_idx_entry entry[64]; };
struct v4l2_encoder_cmd { __u32 cmd, flags; union { struct { __u32 data[8]; } raw; }; };
struct v4l2_decoder_cmd {
  __u32 cmd, flags;
  union {
    struct { __u64 pts; } stop;
    struct { __s32 speed; __u32 format; } start;
    struct { __u32 data[16]; } raw;
  };
};
struct v4l2_vbi_format {
  __u32 sampling_rate, offset, samples_per_line, sample_format;
  __s32 start[2];
  __u32 count[2], flags, reserved[2];
};
struct v4l2_sliced_vbi_format { __u16 service_set, service_lines[2][24]; __u32 io_size, reserved[2]; };
struct v4l2_sliced_vbi_cap { __u16 service_set, service_lines[2][24]; __u32 type, reserved[3]; };
struct v4l2_sliced_vbi_data { __u32 id, field, line, reserved; __u8 data[48]; };
struct v4l2_mpeg_vbi_itv0_line { __ftl_packed __u8 id, data[42]; };
struct v4l2_mpeg_vbi_itv0 {
  __ftl_packed __le32 linemask[2];
  struct v4l2_mpeg_vbi_itv0_line line[35];
};
struct v4l2_mpeg_vbi_ITV0 { __ftl_packed struct v4l2_mpeg_vbi_itv0_line line[36]; };
struct v4l2_mpeg_vbi_fmt_ivtv {
  __ftl_packed __u8 magic[4];
  union { struct v4l2_mpeg_vbi_itv0 itv0; struct v4l2_mpeg_vbi_ITV0 ITV0; };
};
struct v4l2_plane_pix_format { __ftl_packed __u32 sizeimage, bytesperline; __u16 reserved[6]; };
struct v4l2_pix_format_mplane {
  __ftl_packed __u32 width, height, pixelformat, field, colorspace;
  struct v4l2_plane_pix_format plane_fmt[8];
  __u8 num_planes, flags;
  union { __u8 ycbcr_enc, hsv_enc; };
  __u8 quantization, xfer_func, reserved[7];
};
struct v4l2_sdr_format { __ftl_packed __u32 pixelformat, buffersize; __u8 reserved[24]; };
struct v4l2_meta_format {
  __ftl_packed __u32 dataformat, buffersize, width, height, bytesperline;
};
struct v4l2_format {
  __u32 type;
  union {
    struct v4l2_pix_format pix;
    struct v4l2_pix_format_mplane pix_mp;
    struct v4l2_window win;
    struct v4l2_vbi_format vbi;
    struct v4l2_sliced_vbi_format sliced;
    struct v4l2_sdr_format sdr;
    struct v4l2_meta_format meta;
    __u8 raw_data[200];
  } fmt;
};
struct v4l2_streamparm {
  __u32 type;
  union { struct v4l2_captureparm capture; struct v4l2_outputparm output; __u8 raw_data[200]; } parm;
};
struct v4l2_event_vsync { __ftl_packed __u8 field; };
struct v4l2_event_ctrl {
  __u32 changes, type;
  union { __s32 value; __s64 value64; };
  __u32 flags;
  __s32 minimum, maximum, step, default_value;
};
struct v4l2_event_frame_sync { __u32 frame_sequence; };
struct v4l2_event_src_change { __u32 changes; };
struct v4l2_event_motion_det { __u32 flags, frame_sequence, region_mask; };
struct v4l2_event {
  __u32 type;
  union {
    struct v4l2_event_vsync vsync;
    struct v4l2_event_ctrl ctrl;
    struct v4l2_event_frame_sync frame_sync;
    struct v4l2_event_src_change src_change;
    struct v4l2_event_motion_det motion_det;
    __u8 data[64];
  } u;
  __u32 pending, sequence;
  struct timespec timestamp;
  __u32 id, reserved[8];
};
struct v4l2_event_subscription { __u32 type, id, flags, reserved[5]; };
struct v4l2_dbg_match { __ftl_packed __u32 type; union { __u32 addr; char name[32]; }; };
struct v4l2_dbg_register {
  __ftl_packed struct v4l2_dbg_match match;
  __u32 size;
  __u64 reg, val;
};
struct v4l2_dbg_chip_info {
  __ftl_packed struct v4l2_dbg_match match;
  char name[32];
  __u32 flags, reserved[32];
};
struct v4l2_create_buffers {
  __u32 index, count, memory;
  struct v4l2_format format;
  __u32 capabilities, flags, max_num_buffers, reserved[5];
};
struct v4l2_remove_buffers { __u32 index, count, type, reserved[13]; };

//@section-cr linux/v4l2-common.h
struct v4l2_edid { __u32 pad, start_block, blocks, reserved[5]; __u8* edid; };
