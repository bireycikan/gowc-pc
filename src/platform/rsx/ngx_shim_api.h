#pragma once
#include <stdint.h>

struct ID3D12Device;
struct ID3D12GraphicsCommandList;
struct ID3D12Resource;

#define GOWC_NGX_API_VERSION 1

#ifdef __cplusplus
extern "C" {
#endif

typedef void (*gowc_ngx_log_fn)(const char* line);

#define GOWC_NGX_DEPTH_INVERTED 1u
#define GOWC_NGX_MV_JITTERED 2u
#define GOWC_NGX_HDR 4u
#define GOWC_NGX_AUTO_EXPOSURE 8u

typedef struct gowc_ngx_eval {
    ID3D12Resource* color;
    ID3D12Resource* depth;
    ID3D12Resource* motion;
    ID3D12Resource* output;
    ID3D12Resource* exposure;
    ID3D12Resource* reactive;
    float jitter_x, jitter_y;
    float mv_scale_x, mv_scale_y;
    uint32_t render_w, render_h;
    float pre_exposure;
    float frame_ms;
    int reset;
} gowc_ngx_eval;

#ifdef GOWC_NGX_SHIM_BUILD
__declspec(dllexport) int gowc_ngx_version(void);
__declspec(dllexport) int gowc_ngx_init(ID3D12Device* dev, const wchar_t* exe_dir, const wchar_t* data_dir, gowc_ngx_log_fn log);
__declspec(dllexport) int gowc_ngx_render_size(uint32_t out_w, uint32_t out_h, int quality, uint32_t* render_w, uint32_t* render_h);
__declspec(dllexport) int gowc_ngx_create(ID3D12GraphicsCommandList* cl, uint32_t render_w, uint32_t render_h, uint32_t out_w,
                                          uint32_t out_h, int quality, uint32_t flags);
__declspec(dllexport) int gowc_ngx_evaluate(ID3D12GraphicsCommandList* cl, const gowc_ngx_eval* e);
__declspec(dllexport) void gowc_ngx_release(void);
__declspec(dllexport) void gowc_ngx_shutdown(ID3D12Device* dev);
#endif

typedef int (*gowc_ngx_version_fn)(void);
typedef int (*gowc_ngx_init_fn)(ID3D12Device*, const wchar_t*, const wchar_t*, gowc_ngx_log_fn);
typedef int (*gowc_ngx_render_size_fn)(uint32_t, uint32_t, int, uint32_t*, uint32_t*);
typedef int (*gowc_ngx_create_fn)(ID3D12GraphicsCommandList*, uint32_t, uint32_t, uint32_t, uint32_t, int, uint32_t);
typedef int (*gowc_ngx_evaluate_fn)(ID3D12GraphicsCommandList*, const gowc_ngx_eval*);
typedef void (*gowc_ngx_release_fn)(void);
typedef void (*gowc_ngx_shutdown_fn)(ID3D12Device*);

#ifdef __cplusplus
}
#endif
