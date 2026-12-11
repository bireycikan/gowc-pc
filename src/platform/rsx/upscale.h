#pragma once
#include <cstdint>
#include <string>

struct ID3D12Device;
struct ID3D12GraphicsCommandList;
struct ID3D12Resource;

namespace gowc::rsx::ups {

enum Which { kOff = 0, kDLSS = 1, kFSR = 2 };
// the upscaler can be used on this PC (DLSS: an NVIDIA RTX GPU with gowc_ngx.dll + nvngx_dlss.dll beside the exe;
// FSR: the FidelityFX DLLs beside the exe, any Direct3D 12 GPU)
bool available(int which);

// ---------------------------------------------------------------- renderer side (RSX thread)
using WaitIdle = void (*)(void* ctx);   // the renderer waits until the GPU is idle
// timestamp_freq: the queue's GPU timestamp frequency (the upscaling's GPU time in the GOWC_UPS_LOG lines)
void init(ID3D12Device* dev, WaitIdle wait_idle, void* ctx, uint64_t timestamp_freq = 0);

// after each flip: the window's client size, the display buffer's size and the video output's aspect; frame: the
// renderer's frame counter (selects the constant snapshot slot); flips: the flips done (PC: the number of the
// frame about to be drawn, as the game side counts them in flip_written)
void next_frame(uint64_t frame, uint32_t win_w, uint32_t win_h, uint32_t disp_w, uint32_t disp_h, float aspect, uint64_t flips);

bool active();                 // an upscaler is on this frame
bool scene_phase();            // the 3D scene is being drawn at the render size (before the resolve)
float target_scale(int render_scale_setting);    // targets of at least 600x300: their scale now
uint32_t scale_gen(int render_scale_setting);    // render targets made under another value are made again
float output_scale();

// ---- scene draws
bool mv_draw(uint32_t depth_addr);                // a draw into the scene's depth buffer: the motion-vector variant
// (PC) the texture mip LOD bias of the jittered scene draws: log2(render / output size) while the scene is
// drawn at the render size (DLSS Quality -0.58, Performance -1; 0 for DLAA / FSR Native AA), so textures keep the
// output size's detail (the DLSS / FSR guides); test aid GOWC_UPS_MIPBIAS=off (none) or =<n> (n added)
float mip_bias();
void count_mip(bool biased);   // (GOWC_UPS_LOG) a jittered draw's game texture: with mipmaps (biased) or without
// (test aid GOWC_UPS_CUTTEST) the frame `flip` (its number) is to be shot: it is one of the frames after a camera cut
bool cut_shot(uint64_t flip);
std::string vs_variant(const std::string& hlsl);  // shader text of the variants ("" when the text is not as expected)
std::string ps_variant(const std::string& hlsl);
// pc_scale y, z (jitter in clip space), w (reactive: the source alpha weights the color)
void draw_constants(float* pc_scale, bool depth_test, bool src_alpha);
// the motion-vector target (RGBA16F at least w x h; content w_drawn x h_drawn): its RTV (CPU handle), in the
// render-target state, cleared at the first scene draw of the frame
uint64_t mv_rtv(ID3D12GraphicsCommandList* cl, uint32_t w, uint32_t h, uint32_t w_drawn, uint32_t h_drawn);
// vertex constants: a copy kept for the next frame (false: no room this frame, use the frame's upload arena)
bool snapshot(const void* vconst, uint32_t bytes, uint64_t* gpu);
// the constants the same draw used last frame (`cur` when there is no match); records this draw's for the next frame
uint64_t prev_constants(uint64_t key, uint64_t cur, bool cur_kept, bool writes_depth);

// ---- the resolve
void resolve_seen(uint32_t scene_depth_addr);     // (any phase) the frame has the insertion point
struct Tex { ID3D12Resource* res; void* state; uint32_t srv_fmt; };   // state: the renderer's D3D12_RESOURCE_STATES
// the resolved picture and depth (render size rw x rh at 0, 0) through DLSS / FSR to an output-size picture
bool upscale(ID3D12GraphicsCommandList* cl, Tex color, Tex depth, uint32_t rw, uint32_t rh, uint32_t ow, uint32_t oh);
// the upscaled picture into the game's color target (rtv) and the depth, nearest, into its depth target (dsv;
// stencil cleared to `stencil`), both at the output size
void composite(ID3D12GraphicsCommandList* cl, Tex color, uint64_t rtv, uint32_t rtv_fmt, Tex depth, uint64_t dsv, uint32_t dsv_fmt,
               uint8_t stencil, uint32_t ow, uint32_t oh);

// ---------------------------------------------------------------- game side (PC: the history reset at cuts)
// The game thread reports each frame's camera; the RSX thread compares it with the previous frame's at the upscale and
// resets the history when the camera jumped (a cut). Cameras are tagged with the flips written before them, so the
// RSX thread takes the one of the frame it draws, not whatever the game thread reached meanwhile.
void flip_written();   // (sdk gcm write_flip) a flip was written into the command buffer
// a live view that draws the world, once its matrices are current: its camera -> world matrix (row vectors: rows 0-2
// the camera's axes, row 3 its position), tan of half its horizontal field of view, its viewport's share of the
// screen. The frame's largest such view is its camera. tan_y, z_near and z_far (positive distances in the games'
// units) go to FSR's depth heuristics; 0 leaves its defaults.
void camera(const float m[16], float tan_x, float area, float tan_y = 0, float z_near = 0, float z_far = 0);

}  // namespace gowc::rsx::ups
