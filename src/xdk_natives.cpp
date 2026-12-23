// Functions of the XDK's libraries done by Any360's host code (any360/host/xdk_natives.h, any360/host/d3d_draw.h)
// instead of their recompiled code, beside the C runtime functions the CMake helper finds on its own (CMakeLists.txt).
// Each binding keeps the function's own code as its fallback; --any360_xdk_natives=false runs the functions' own code
// alone. The addresses are this title's builds of the functions (Any360's db/xdk.json; titles/svr2009/d3d_names.json
// for the D3D runtime, each in a library range of titles/svr2009/modules.json).
#include <bit>
#include <cstring>

#include "any360/host/d3d_cases.h"
#include "any360/host/d3d_draw.h"
#include "any360/host/d3d_selftest.h"
#include "any360/host/xdk_natives.h"
#include "d3d_layout.h"

// The D3D device layout of this title's runtime (src/d3d_layout.h, generated from Any360's
// titles/svr2009/d3d_layout.json), set before the title's first D3D call.
[[maybe_unused]] static const bool kD3dLayoutSet =
    (::any360::host::rexglue::xdk::SetD3dLayout(svr2009_d3d::kLayout), true);

// The guest function at `address` runs Any360's D3D handler `handler` (any360::host::rexglue::d3d_draw), with its
// own code as the fallback.
#define SVR2009_BIND_D3D(address, handler)                                                                 \
  extern "C" void __imp__sub_##address(PPCContext& __restrict ctx, uint8_t* base);                         \
  extern "C" void sub_##address(PPCContext& __restrict ctx, uint8_t* base) {                               \
    ::any360::host::rexglue::d3d_draw::handler(ctx, base, &__imp__sub_##address);                          \
  }

// The D3D runtime's GPU wait step: its callers in the runtime (the ring-space wait D3D_RingMakeSpace sub_82256938
// among them) loop on it while the GPU has not passed a ring position or written a fence. Recompiled, its pauses are
// nothing and the loop spins a processor; with the graphics on Any360 it sleeps until the GPU moves on instead
// (any360_d3d_wait_sleep). r3: a structure whose first word is the device. The D3D self-test (any360_d3d_selftest)
// starts from here.
extern "C" void __imp__sub_82257958(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_82257958(PPCContext& __restrict ctx, uint8_t* base) {
  uint32_t device;
  std::memcpy(&device, base + ctx.r3.u32, 4);
  ::any360::host::rexglue::d3d::SawDevice(ctx, base, std::byteswap(device));
  ::any360::host::rexglue::xdk::D3dGpuWaitStep(ctx, base, &__imp__sub_82257958);
}

// The C runtime and XAPI.
ANY360_XDK_BIND(82586940, CrtGetExp)
ANY360_XDK_BIND(8258F980, CrtMbtowc)
ANY360_XDK_BIND(8257EC00, CrtStrchr)
ANY360_XDK_BIND(8257E4B0, CrtStrrchr)
ANY360_XDK_BIND(82580678, CrtStrncat)
ANY360_XDK_BIND(8257C560, CrtStrncpy)
ANY360_XDK_BIND(8257E8F8, CrtWcscmp)
ANY360_XDK_BIND(8257E628, CrtWcslen)
ANY360_XDK_BIND(8257E6B0, CrtWcsncpy)
ANY360_XDK_BIND(8224D028, XapiGetLastError)
ANY360_XDK_BIND(8224CFD8, XapiSetLastError)

// XAudio's mix (xdk::XAudioMix): lock 0x82CDB0D0, XMemSet sub_8224C590 steps by the global 0x827BA9A4; its ramp
// sub_82760860 (form B); the I3DL2 reverb (xdk::XAudioI3dl2Reverb), build A; vmaddfp split (Any360's
// tools/xaudio_bindings.py svr2009).
ANY360_XDK_BIND_XAUDIO_MIX(82760980, 0x82CDB0D0, 0x827BA9A4, kSplit)
ANY360_XDK_BIND_XAUDIO_MIX_RAMP(82760860, kB, kSplit)
ANY360_XDK_BIND_XAUDIO_I3DL2(8275DD78, kA, kSplit)
// XAudio's process of an I3DL2 effect (xdk::XAudioI3dl2Process): the mix's lock, then the reverb bound above; its
// submit of the XMA contexts (xdk::XAudioXmaSubmit), no stack slots.
ANY360_XDK_BIND_XAUDIO_I3DL2_PROCESS(8275F548, 0x82CDB0D0, 8275DD78)
ANY360_XDK_BIND_XAUDIO_XMA_SUBMIT(8275A458, kNone)

// The D3D runtime's render state setters, through the device fields of this title's layout (state_dirty,
// vte_control, clip_control, mode_control, color_control, depth_control, depth_word, wrapping, the stencil
// words, the blend words, reset_index, index_buffer), the dirty words' upload at command_cursor; resources' type,
// reference counts and unlock, the format block table, texture dimensions.
namespace {
namespace xs = ::any360::host::rexglue::xdk::d3d_state;
namespace xf = ::any360::xdk::d3d_fields;
}  // namespace
ANY360_XDK_BIND(822582C8, D3dState<xs::BlendEnable>)
ANY360_XDK_BIND(82258658, D3dState<xs::SeparateAlphaBlend>)
ANY360_XDK_BIND(82259458, D3dState<xs::ViewportEnable>)
ANY360_XDK_BIND(82259818, D3dState<xs::Field<xf::kPrimitiveResetIndex>>)
ANY360_XDK_BIND(82259A88, D3dState<xs::Field<xf::kHiZControlByte1>>)
ANY360_XDK_BIND(82260DA0, D3dState<xs::SetIndices>)
ANY360_XDK_BIND(82258230, D3dState<xs::CullMode>)
ANY360_XDK_BIND(82258290, D3dState<xs::AlphaTestEnable>)
ANY360_XDK_BIND(82258750, D3dState<xs::AlphaFunc>)
ANY360_XDK_BIND(82258998, D3dState<xs::ZWriteEnable>)
ANY360_XDK_BIND(82258260, D3dState<xs::Field<xf::kFillMode>>)
ANY360_XDK_BIND(82258EA0, D3dState<xs::Field<xf::kMultiSampleAntiAlias>>)
ANY360_XDK_BIND(822597E8, D3dState<xs::Field<xf::kPrimitiveResetEnable>>)
ANY360_XDK_BIND(822589C8, D3dState<xs::Field<xf::kZFunc>>)
ANY360_XDK_BIND(82258A40, D3dState<xs::Field<xf::kTwoSidedStencilMode>>)
ANY360_XDK_BIND(82258A78, D3dState<xs::Field<xf::kStencilFunc>>)
ANY360_XDK_BIND(82258AA8, D3dState<xs::Field<xf::kStencilFail>>)
ANY360_XDK_BIND(82258B18, D3dState<xs::Field<xf::kStencilPass>>)
ANY360_XDK_BIND(82258AE0, D3dState<xs::Field<xf::kStencilZFail>>)
ANY360_XDK_BIND(82258B48, D3dState<xs::Field<xf::kCcwStencilFunc>>)
ANY360_XDK_BIND(82258B78, D3dState<xs::Field<xf::kCcwStencilFail>>)
ANY360_XDK_BIND(82258BE8, D3dState<xs::Field<xf::kCcwStencilPass>>)
ANY360_XDK_BIND(82258BB0, D3dState<xs::Field<xf::kCcwStencilZFail>>)
ANY360_XDK_BIND(82259840, D3dState<xs::Field<xf::kAlphaToMaskEnable>>)
ANY360_XDK_BIND(82259870, D3dState<xs::Field<xf::kAlphaToMaskOffsets>>)
ANY360_XDK_BIND(822590F8, D3dState<xs::Field<xf::kWrap0>>)
ANY360_XDK_BIND(82259208, D3dState<xs::Field<xf::kWrap7>>)
ANY360_XDK_BIND(822599F8, D3dState<xs::Field<xf::kHiZControlBit3>>)
ANY360_XDK_BIND(82259A28, D3dState<xs::Field<xf::kHiZControlBit2>>)
ANY360_XDK_BIND(82259A58, D3dState<xs::Field<xf::kHiZControlBit5>>)
ANY360_XDK_BIND_WITH(8225CAC8, D3dDirtyWords, svr2009_d3d::kLayout.command_cursor)
ANY360_XDK_BIND(82251DD0, D3dState<xs::ResourceType>)
ANY360_XDK_BIND(82252818, D3dState<xs::VertexBufferUnlock>)
ANY360_XDK_BIND(82253350, D3dState<xs::FormatBlock>)
ANY360_XDK_BIND(82253178, D3dState<xs::TextureDimensions>)
SVR2009_BIND_D3D(822525A0, ResourceAddRefOrOriginal)
SVR2009_BIND_D3D(82252618, ResourceReleaseOrOriginal)

// The function D3DResource_Release calls on a resource whose count reached 0.
extern "C" void sub_82251E60(PPCContext& __restrict ctx, uint8_t* base);
[[maybe_unused]] static const bool kDestroyResourceSet =
    (::any360::host::rexglue::d3d_draw::g_runtime.destroy_resource = &sub_82251E60, true);

// The D3D self-test's cases (any360_d3d_selftest, Any360's docs/D3D.md): each bound function both ways on generated
// inputs.
extern "C" void __imp__sub_82251DD0(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void __imp__sub_82253350(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void __imp__sub_822525A0(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void __imp__sub_82252618(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void __imp__sub_82259458(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void __imp__sub_8225CAC8(PPCContext& __restrict ctx, uint8_t* base);
namespace {
namespace cs = any360::host::rexglue::d3d::state;
}  // namespace
ANY360_D3D_CASE(resource_type, "D3DResource GetType", __imp__sub_82251DD0, State<xs::ResourceType, cs::ResourceTypes>);
ANY360_D3D_CASE(format_block, "Format block", __imp__sub_82253350, State<xs::FormatBlock, cs::FormatBlocks>);
ANY360_D3D_CASE(resource_addref, "Resource AddRef", __imp__sub_822525A0, state::ResourceRefCountCase<false>);
ANY360_D3D_CASE(resource_release, "Resource Release", __imp__sub_82252618, state::ResourceRefCountCase<true>);
ANY360_D3D_CASE(viewport_enable, "ViewportEnable", __imp__sub_82259458, State<xs::ViewportEnable, cs::ViewportEnable>);
ANY360_D3D_CASE(dirty_words, "dirty words", __imp__sub_8225CAC8, DirtyUpload<48, true>);
