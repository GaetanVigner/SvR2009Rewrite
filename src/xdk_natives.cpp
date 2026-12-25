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

// The D3D device layout of this title's runtime (d3d_layout.h, written at build time from Any360's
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
// (any360_d3d_wait_sleep; proven on the title's own code, Any360 0.1.1439). r3: a structure whose first word is the
// device. The D3D self-test (any360_d3d_selftest) starts from here.
extern "C" void __imp__sub_82257958(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_82257958(PPCContext& __restrict ctx, uint8_t* base) {
  uint32_t device;
  std::memcpy(&device, base + ctx.r3.u32, 4);
  ::any360::host::rexglue::d3d::SawDevice(ctx, base, std::byteswap(device));
  ::any360::host::rexglue::xdk::D3dGpuWaitStep(ctx, base, &__imp__sub_82257958);
}

// The C runtime and XAPI. mbtowc, strrchr, strncat, wcscmp, wcslen, wcsncpy, tolower, sin, cos, XMemCpy and XMemSet
// are proven on the title's own code (Any360 0.1.1439, tools/own_code_checks.py svr2009); no run reaches the first
// six (0.1.1204 match verify). mbtowc runs only with --any360_xdk_unchecked.
ANY360_XDK_BIND(82586940, CrtGetExp)
ANY360_XDK_BIND(8257EC00, CrtStrchr)
ANY360_XDK_BIND(8257C560, CrtStrncpy)
ANY360_XDK_BIND(8224D028, XapiGetLastError)
ANY360_XDK_BIND(8224CFD8, XapiSetLastError)
ANY360_XDK_BIND(8257BDA0, CrtMemset)
static constexpr ::any360::xdk::CrtAtan2Build kAtan2{0x827CDB80};
ANY360_XDK_BIND_WITH(8257C6A8, CrtAtan2, kAtan2)
ANY360_XDK_BIND(8258F980, CrtMbtowc)
ANY360_XDK_BIND(8257E4B0, CrtStrrchr)
ANY360_XDK_BIND(82580678, CrtStrncat)
ANY360_XDK_BIND(8257E8F8, CrtWcscmp)
ANY360_XDK_BIND(8257E628, CrtWcslen)
ANY360_XDK_BIND(8257E6B0, CrtWcsncpy)
ANY360_XDK_BIND(8257E9C0, CrtTolower)
// sin and cos with this build's tables (CrtTrigBuild: table, one, big, sin's value and quadrant offsets, f30/f31
// saved).
static constexpr ::any360::xdk::CrtTrigBuild kTrig{0x827CDC38u, 0x8204F8F8u, 0x827CE3B8u, 24u, 32u, true};
ANY360_XDK_BIND_WITH(8257C7D8, CrtSin, kTrig)
ANY360_XDK_BIND_WITH(8257C8B8, CrtCos, kTrig)
// XMemCpy and XMemSet step by the globals 0x827BA990 and 0x827BA9A4.
ANY360_XDK_BIND_WITH(8224BE28, XMemCpy, 0x827BA990u)
ANY360_XDK_BIND_WITH(8224C590, XMemSet, 0x827BA9A4u)

// XAudio's mix (xdk::XAudioMix): lock 0x82CDB0D0, XMemSet sub_8224C590 steps by the global 0x827BA9A4; its ramp
// sub_82760860 (form B); the I3DL2 reverb (xdk::XAudioI3dl2Reverb), build A; vmaddfp fused (Any360's
// tools/xaudio_bindings.py svr2009).
ANY360_XDK_BIND_XAUDIO_MIX(82760980, 0x82CDB0D0, 0x827BA9A4, kFused)
ANY360_XDK_BIND_XAUDIO_MIX_RAMP(82760860, kB, kFused)
ANY360_XDK_BIND_XAUDIO_I3DL2(8275DD78, kA, kFused)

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
// D3D_LinkShaders: this runtime passes its arguments from r4 and lays its shader parts out as <8, 20, 9> (Any360's
// tools/d3d_link_shaders.py; proven on the title's own code, Any360 0.1.1476).
ANY360_D3D_BIND(8225D750, LinkShadersWith<4, 8, 20, 9>)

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
extern "C" void __imp__sub_822582C8(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void __imp__sub_82258658(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void __imp__sub_82259818(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void __imp__sub_82259A88(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void __imp__sub_82260DA0(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void __imp__sub_82258230(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void __imp__sub_82258290(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void __imp__sub_82258750(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void __imp__sub_82258998(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void __imp__sub_82258260(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void __imp__sub_82258EA0(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void __imp__sub_822597E8(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void __imp__sub_822589C8(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void __imp__sub_82258A40(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void __imp__sub_82258A78(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void __imp__sub_82258AA8(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void __imp__sub_82258B18(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void __imp__sub_82258AE0(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void __imp__sub_82258B48(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void __imp__sub_82258B78(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void __imp__sub_82258BE8(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void __imp__sub_82258BB0(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void __imp__sub_82259840(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void __imp__sub_82259870(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void __imp__sub_822590F8(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void __imp__sub_82259208(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void __imp__sub_822599F8(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void __imp__sub_82259A28(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void __imp__sub_82259A58(PPCContext& __restrict ctx, uint8_t* base);
namespace {
namespace cs = any360::host::rexglue::d3d::state;
}  // namespace
ANY360_D3D_CASE(resource_type, "D3DResource GetType", __imp__sub_82251DD0, State<xs::ResourceType, cs::ResourceTypes>);
ANY360_D3D_CASE(format_block, "Format block", __imp__sub_82253350, State<xs::FormatBlock, cs::FormatBlocks>);
ANY360_D3D_CASE(resource_addref, "Resource AddRef", __imp__sub_822525A0, state::ResourceRefCountCase<false>);
ANY360_D3D_CASE(resource_release, "Resource Release", __imp__sub_82252618, state::ResourceRefCountCase<true>);
ANY360_D3D_CASE(viewport_enable, "ViewportEnable", __imp__sub_82259458, State<xs::ViewportEnable, cs::ViewportEnable>);
ANY360_D3D_CASE(dirty_words, "dirty words", __imp__sub_8225CAC8, DirtyUpload<48, true>);
ANY360_D3D_CASE(state_822582C8, "BlendEnable", __imp__sub_822582C8, State<xs::BlendEnable, cs::Blend>);
ANY360_D3D_CASE(state_82258658, "SeparateAlphaBlend", __imp__sub_82258658, State<xs::SeparateAlphaBlend, cs::Blend>);
ANY360_D3D_CASE(state_82259818, "Field PrimitiveResetIndex", __imp__sub_82259818, State<xs::Field<xf::kPrimitiveResetIndex>, cs::FieldInputs<xf::kPrimitiveResetIndex>>);
ANY360_D3D_CASE(state_82259A88, "Field HiZControlByte1", __imp__sub_82259A88, State<xs::Field<xf::kHiZControlByte1>, cs::FieldInputs<xf::kHiZControlByte1>>);
ANY360_D3D_CASE(state_82260DA0, "SetIndices", __imp__sub_82260DA0, State<xs::SetIndices, cs::RenderStateFields>);
ANY360_D3D_CASE(state_82258230, "CullMode", __imp__sub_82258230, State<xs::CullMode, cs::RenderStateFields>);
ANY360_D3D_CASE(state_82258290, "AlphaTestEnable", __imp__sub_82258290, State<xs::AlphaTestEnable, cs::RenderStateFields>);
ANY360_D3D_CASE(state_82258750, "AlphaFunc", __imp__sub_82258750, State<xs::AlphaFunc, cs::RenderStateFields>);
ANY360_D3D_CASE(state_82258998, "ZWriteEnable", __imp__sub_82258998, State<xs::ZWriteEnable, cs::RenderStateFields>);
ANY360_D3D_CASE(state_82258260, "Field FillMode", __imp__sub_82258260, State<xs::Field<xf::kFillMode>, cs::FieldInputs<xf::kFillMode>>);
ANY360_D3D_CASE(state_82258EA0, "Field MultiSampleAntiAlias", __imp__sub_82258EA0, State<xs::Field<xf::kMultiSampleAntiAlias>, cs::FieldInputs<xf::kMultiSampleAntiAlias>>);
ANY360_D3D_CASE(state_822597E8, "Field PrimitiveResetEnable", __imp__sub_822597E8, State<xs::Field<xf::kPrimitiveResetEnable>, cs::FieldInputs<xf::kPrimitiveResetEnable>>);
ANY360_D3D_CASE(state_822589C8, "Field ZFunc", __imp__sub_822589C8, State<xs::Field<xf::kZFunc>, cs::FieldInputs<xf::kZFunc>>);
ANY360_D3D_CASE(state_82258A40, "Field TwoSidedStencilMode", __imp__sub_82258A40, State<xs::Field<xf::kTwoSidedStencilMode>, cs::FieldInputs<xf::kTwoSidedStencilMode>>);
ANY360_D3D_CASE(state_82258A78, "Field StencilFunc", __imp__sub_82258A78, State<xs::Field<xf::kStencilFunc>, cs::FieldInputs<xf::kStencilFunc>>);
ANY360_D3D_CASE(state_82258AA8, "Field StencilFail", __imp__sub_82258AA8, State<xs::Field<xf::kStencilFail>, cs::FieldInputs<xf::kStencilFail>>);
ANY360_D3D_CASE(state_82258B18, "Field StencilPass", __imp__sub_82258B18, State<xs::Field<xf::kStencilPass>, cs::FieldInputs<xf::kStencilPass>>);
ANY360_D3D_CASE(state_82258AE0, "Field StencilZFail", __imp__sub_82258AE0, State<xs::Field<xf::kStencilZFail>, cs::FieldInputs<xf::kStencilZFail>>);
ANY360_D3D_CASE(state_82258B48, "Field CcwStencilFunc", __imp__sub_82258B48, State<xs::Field<xf::kCcwStencilFunc>, cs::FieldInputs<xf::kCcwStencilFunc>>);
ANY360_D3D_CASE(state_82258B78, "Field CcwStencilFail", __imp__sub_82258B78, State<xs::Field<xf::kCcwStencilFail>, cs::FieldInputs<xf::kCcwStencilFail>>);
ANY360_D3D_CASE(state_82258BE8, "Field CcwStencilPass", __imp__sub_82258BE8, State<xs::Field<xf::kCcwStencilPass>, cs::FieldInputs<xf::kCcwStencilPass>>);
ANY360_D3D_CASE(state_82258BB0, "Field CcwStencilZFail", __imp__sub_82258BB0, State<xs::Field<xf::kCcwStencilZFail>, cs::FieldInputs<xf::kCcwStencilZFail>>);
ANY360_D3D_CASE(state_82259840, "Field AlphaToMaskEnable", __imp__sub_82259840, State<xs::Field<xf::kAlphaToMaskEnable>, cs::FieldInputs<xf::kAlphaToMaskEnable>>);
ANY360_D3D_CASE(state_82259870, "Field AlphaToMaskOffsets", __imp__sub_82259870, State<xs::Field<xf::kAlphaToMaskOffsets>, cs::FieldInputs<xf::kAlphaToMaskOffsets>>);
ANY360_D3D_CASE(state_822590F8, "Field Wrap0", __imp__sub_822590F8, State<xs::Field<xf::kWrap0>, cs::FieldInputs<xf::kWrap0>>);
ANY360_D3D_CASE(state_82259208, "Field Wrap7", __imp__sub_82259208, State<xs::Field<xf::kWrap7>, cs::FieldInputs<xf::kWrap7>>);
ANY360_D3D_CASE(state_822599F8, "Field HiZControlBit3", __imp__sub_822599F8, State<xs::Field<xf::kHiZControlBit3>, cs::FieldInputs<xf::kHiZControlBit3>>);
ANY360_D3D_CASE(state_82259A28, "Field HiZControlBit2", __imp__sub_82259A28, State<xs::Field<xf::kHiZControlBit2>, cs::FieldInputs<xf::kHiZControlBit2>>);
ANY360_D3D_CASE(state_82259A58, "Field HiZControlBit5", __imp__sub_82259A58, State<xs::Field<xf::kHiZControlBit5>, cs::FieldInputs<xf::kHiZControlBit5>>);
ANY360_D3D_CASE(shader_link, "shader link", __imp__sub_8225D750, state::ShaderLinkWith<4, 8, 20, 9>);
