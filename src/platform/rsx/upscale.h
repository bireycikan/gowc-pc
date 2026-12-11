#pragma once
#include <cstdint>
#include <string>

struct ID3D12Device;
struct ID3D12GraphicsCommandList;
struct ID3D12Resource;

namespace gowc::rsx::ups {

enum Which { kOff = 0, kDLSS = 1, kFSR = 2 };
bool available(int which);

using WaitIdle = void (*)(void* ctx);
void init(ID3D12Device* dev, WaitIdle wait_idle, void* ctx, uint64_t timestamp_freq = 0);

void next_frame(uint64_t frame, uint32_t win_w, uint32_t win_h, uint32_t disp_w, uint32_t disp_h, float aspect, uint64_t flips);

bool active();
bool scene_phase();
float target_scale(int render_scale_setting);
uint32_t scale_gen(int render_scale_setting);
float output_scale();

bool mv_draw(uint32_t depth_addr);
float mip_bias();
void count_mip(bool biased);
bool cut_shot(uint64_t flip);
std::string vs_variant(const std::string& hlsl);
std::string ps_variant(const std::string& hlsl);
void draw_constants(float* pc_scale, bool depth_test, bool src_alpha);
uint64_t mv_rtv(ID3D12GraphicsCommandList* cl, uint32_t w, uint32_t h, uint32_t w_drawn, uint32_t h_drawn);
bool snapshot(const void* vconst, uint32_t bytes, uint64_t* gpu);
uint64_t prev_constants(uint64_t key, uint64_t cur, bool cur_kept, bool writes_depth);

void resolve_seen(uint32_t scene_depth_addr);
struct Tex { ID3D12Resource* res; void* state; uint32_t srv_fmt; };
bool upscale(ID3D12GraphicsCommandList* cl, Tex color, Tex depth, uint32_t rw, uint32_t rh, uint32_t ow, uint32_t oh);
void composite(ID3D12GraphicsCommandList* cl, Tex color, uint64_t rtv, uint32_t rtv_fmt, Tex depth, uint64_t dsv, uint32_t dsv_fmt,
               uint8_t stencil, uint32_t ow, uint32_t oh);

void flip_written();
void camera(const float m[16], float tan_x, float area, float tan_y = 0, float z_near = 0, float z_far = 0);

}
