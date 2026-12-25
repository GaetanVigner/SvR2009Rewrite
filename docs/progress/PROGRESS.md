# WWE SmackDown vs. Raw 2009: rewrite progress

Generated on 2026-12-25 by [Any360](https://github.com/GaetanVigner/Any360)'s `tools/title_progress.py`. Built and tested with Any360 0.1.1391 (20f18942). What is still missing, step by step: [ROADMAP.md](ROADMAP.md). Every function: [functions.csv](functions.csv). Counts: [progress.json](progress.json).

![Progress](progress.svg)

## Where it stands

| Axis | Done | Of | Share | Notes |
|---|---|---|---|---|
| System calls on `any360::sys` | 255 | 267 | 96% | all eight groups, by default (`--any360_sys_groups=none` for ReXGlue's kernel) |
| Graphics on `any360::gfx` (GPU features Any360 handles) | 285 | 286 | 100% | by default (`--any360_gpu=false` for ReXGlue's GPU) |
| Host (XEX loader, address space, threads, window, input, audio output) | 0 | 2 | 0% | ReXGlue's host runs the title; Any360 steps 13 and 14 |
| Game functions rewritten in C++ | 0 | 23,408 | 0% | 0 more verified against the original in the sandbox |
| Library functions (SDK, middleware) replaced | 59 | 2,474 | 2.4% | replaced as units, not decompiled |
| Middleware functions (third-party physics, AI, scripting, video) | - | 4,446 | - | kept recompiled or relinked from the vendor's library, not rewritten |
| Instructions of rewritten functions | 3,151 | 1,749,160 | 0.2% | PowerPC instructions of the original |

## System calls

The 267 kernel and XAM functions the title imports, by the group a title switches to `any360::sys` at once. **any360**: on any360::sys in this title. **opt-in**: bound to any360::sys behind a flag that is off by default: ReXGlue's runtime answers it. **ready**: native in Any360, its binding not in this title yet. **unbound**: native in Any360, bound by nothing yet: ReXGlue's runtime answers it. **runtime**: ReXGlue's runtime, not in Any360. **stub**: a stub in every runtime. **missing**: provided by nothing.

| Group | any360 | opt-in | ready | unbound | runtime | stub | missing | Total |
|---|---|---|---|---|---|---|---|---|
| stateless | 41 | 0 | 0 | 0 | 0 | 0 | 0 | 41 |
| files | 26 | 0 | 0 | 0 | 0 | 0 | 0 | 26 |
| objects | 24 | 0 | 0 | 0 | 0 | 0 | 0 | 24 |
| threads | 29 | 0 | 0 | 0 | 0 | 0 | 0 | 29 |
| memory | 14 | 0 | 0 | 0 | 0 | 0 | 0 | 14 |
| xam | 86 | 0 | 0 | 0 | 0 | 1 | 0 | 87 |
| input | 4 | 0 | 0 | 0 | 0 | 0 | 0 | 4 |
| audio | 21 | 0 | 0 | 0 | 0 | 0 | 0 | 21 |
| video | 10 | 0 | 0 | 11 | 0 | 0 | 0 | 21 |

<details><summary>Every call</summary>

| Group | Library | Function | State |
|---|---|---|---|
| stateless | xboxkrnl | `DbgBreakPoint` | any360 |
| stateless | xboxkrnl | `DbgPrint` | any360 |
| stateless | xboxkrnl | `ExGetXConfigSetting` | any360 |
| stateless | xboxkrnl | `KeBugCheck` | any360 |
| stateless | xboxkrnl | `KeBugCheckEx` | any360 |
| stateless | xboxkrnl | `RtlCompareMemoryUlong` | any360 |
| stateless | xboxkrnl | `RtlCompareStringN` | any360 |
| stateless | xboxkrnl | `RtlComputeCrc32` | any360 |
| stateless | xboxkrnl | `RtlFillMemoryUlong` | any360 |
| stateless | xboxkrnl | `RtlImageXexHeaderField` | any360 |
| stateless | xboxkrnl | `RtlInitAnsiString` | any360 |
| stateless | xboxkrnl | `RtlMultiByteToUnicodeN` | any360 |
| stateless | xboxkrnl | `RtlNtStatusToDosError` | any360 |
| stateless | xboxkrnl | `RtlRaiseException` | any360 |
| stateless | xboxkrnl | `RtlTimeFieldsToTime` | any360 |
| stateless | xboxkrnl | `RtlTimeToTimeFields` | any360 |
| stateless | xboxkrnl | `RtlUnicodeToMultiByteN` | any360 |
| stateless | xboxkrnl | `RtlUnwind` | any360 |
| stateless | xboxkrnl | `RtlUpcaseUnicodeChar` | any360 |
| stateless | xam | `XGetAVPack` | any360 |
| stateless | xam | `XGetGameRegion` | any360 |
| stateless | xam | `XGetLanguage` | any360 |
| stateless | xam | `XamGetExecutionId` | any360 |
| stateless | xam | `XamGetSystemVersion` | any360 |
| stateless | xam | `XamVoiceClose` | any360 |
| stateless | xam | `XamVoiceCreate` | any360 |
| stateless | xam | `XamVoiceHeadsetPresent` | any360 |
| stateless | xam | `XamVoiceSubmitPacket` | any360 |
| stateless | xboxkrnl | `XeCryptMd5Final` | any360 |
| stateless | xboxkrnl | `XeCryptMd5Init` | any360 |
| stateless | xboxkrnl | `XeCryptMd5Update` | any360 |
| stateless | xboxkrnl | `XeCryptSha` | any360 |
| stateless | xboxkrnl | `XeCryptShaFinal` | any360 |
| stateless | xboxkrnl | `XeCryptShaInit` | any360 |
| stateless | xboxkrnl | `XeCryptShaUpdate` | any360 |
| stateless | xboxkrnl | `XeKeysConsolePrivateKeySign` | any360 |
| stateless | xboxkrnl | `XeKeysConsoleSignatureVerification` | any360 |
| stateless | xboxkrnl | `__C_specific_handler` | any360 |
| stateless | xboxkrnl | `_snprintf` | any360 |
| stateless | xboxkrnl | `_vsnprintf` | any360 |
| stateless | xboxkrnl | `sprintf` | any360 |
| files | xboxkrnl | `FscSetCacheElementCount` | any360 |
| files | xboxkrnl | `IoCheckShareAccess` | any360 |
| files | xboxkrnl | `IoCompleteRequest` | any360 |
| files | xboxkrnl | `IoCreateDevice` | any360 |
| files | xboxkrnl | `IoDeleteDevice` | any360 |
| files | xboxkrnl | `IoDismountVolume` | any360 |
| files | xboxkrnl | `IoDismountVolumeByFileHandle` | any360 |
| files | xboxkrnl | `IoInvalidDeviceRequest` | any360 |
| files | xboxkrnl | `IoRemoveShareAccess` | any360 |
| files | xboxkrnl | `IoSetShareAccess` | any360 |
| files | xboxkrnl | `NtCreateFile` | any360 |
| files | xboxkrnl | `NtDeviceIoControlFile` | any360 |
| files | xboxkrnl | `NtFlushBuffersFile` | any360 |
| files | xboxkrnl | `NtOpenFile` | any360 |
| files | xboxkrnl | `NtQueryDirectoryFile` | any360 |
| files | xboxkrnl | `NtQueryFullAttributesFile` | any360 |
| files | xboxkrnl | `NtQueryInformationFile` | any360 |
| files | xboxkrnl | `NtQueryVolumeInformationFile` | any360 |
| files | xboxkrnl | `NtReadFile` | any360 |
| files | xboxkrnl | `NtReadFileScatter` | any360 |
| files | xboxkrnl | `NtSetInformationFile` | any360 |
| files | xboxkrnl | `NtWriteFile` | any360 |
| files | xboxkrnl | `ObCreateSymbolicLink` | any360 |
| files | xboxkrnl | `ObDeleteSymbolicLink` | any360 |
| files | xboxkrnl | `StfsControlDevice` | any360 |
| files | xboxkrnl | `StfsCreateDevice` | any360 |
| objects | xboxkrnl | `KeInitializeSemaphore` | any360 |
| objects | xboxkrnl | `KeReleaseSemaphore` | any360 |
| objects | xboxkrnl | `KeResetEvent` | any360 |
| objects | xboxkrnl | `KeSetEvent` | any360 |
| objects | xboxkrnl | `KeWaitForMultipleObjects` | any360 |
| objects | xboxkrnl | `KeWaitForSingleObject` | any360 |
| objects | xboxkrnl | `NtCancelTimer` | any360 |
| objects | xboxkrnl | `NtClearEvent` | any360 |
| objects | xboxkrnl | `NtClose` | any360 |
| objects | xboxkrnl | `NtCreateEvent` | any360 |
| objects | xboxkrnl | `NtCreateMutant` | any360 |
| objects | xboxkrnl | `NtCreateSemaphore` | any360 |
| objects | xboxkrnl | `NtCreateTimer` | any360 |
| objects | xboxkrnl | `NtDuplicateObject` | any360 |
| objects | xboxkrnl | `NtReleaseMutant` | any360 |
| objects | xboxkrnl | `NtReleaseSemaphore` | any360 |
| objects | xboxkrnl | `NtSetEvent` | any360 |
| objects | xboxkrnl | `NtSetTimerEx` | any360 |
| objects | xboxkrnl | `NtWaitForMultipleObjectsEx` | any360 |
| objects | xboxkrnl | `NtWaitForSingleObjectEx` | any360 |
| objects | xboxkrnl | `ObDereferenceObject` | any360 |
| objects | xboxkrnl | `ObIsTitleObject` | any360 |
| objects | xboxkrnl | `ObReferenceObject` | any360 |
| objects | xboxkrnl | `ObReferenceObjectByHandle` | any360 |
| threads | xboxkrnl | `ExCreateThread` | any360 |
| threads | xboxkrnl | `ExTerminateThread` | any360 |
| threads | xboxkrnl | `HalReturnToFirmware` | any360 |
| threads | xboxkrnl | `KeAcquireSpinLockAtRaisedIrql` | any360 |
| threads | xboxkrnl | `KeDelayExecutionThread` | any360 |
| threads | xboxkrnl | `KeEnterCriticalRegion` | any360 |
| threads | xboxkrnl | `KeGetCurrentProcessType` | any360 |
| threads | xboxkrnl | `KeLeaveCriticalRegion` | any360 |
| threads | xboxkrnl | `KeQueryPerformanceFrequency` | any360 |
| threads | xboxkrnl | `KeQuerySystemTime` | any360 |
| threads | xboxkrnl | `KeRaiseIrqlToDpcLevel` | any360 |
| threads | xboxkrnl | `KeReleaseSpinLockFromRaisedIrql` | any360 |
| threads | xboxkrnl | `KeResumeThread` | any360 |
| threads | xboxkrnl | `KeSetAffinityThread` | any360 |
| threads | xboxkrnl | `KeSetBasePriorityThread` | any360 |
| threads | xboxkrnl | `KeTlsAlloc` | any360 |
| threads | xboxkrnl | `KeTlsFree` | any360 |
| threads | xboxkrnl | `KeTlsGetValue` | any360 |
| threads | xboxkrnl | `KeTlsSetValue` | any360 |
| threads | xboxkrnl | `KfAcquireSpinLock` | any360 |
| threads | xboxkrnl | `KfLowerIrql` | any360 |
| threads | xboxkrnl | `KfReleaseSpinLock` | any360 |
| threads | xboxkrnl | `KiApcNormalRoutineNop` | any360 |
| threads | xboxkrnl | `NtResumeThread` | any360 |
| threads | xboxkrnl | `RtlEnterCriticalSection` | any360 |
| threads | xboxkrnl | `RtlInitializeCriticalSection` | any360 |
| threads | xboxkrnl | `RtlInitializeCriticalSectionAndSpinCount` | any360 |
| threads | xboxkrnl | `RtlLeaveCriticalSection` | any360 |
| threads | xboxkrnl | `RtlTryEnterCriticalSection` | any360 |
| memory | xboxkrnl | `ExAllocatePoolTypeWithTag` | any360 |
| memory | xboxkrnl | `ExFreePool` | any360 |
| memory | xboxkrnl | `KeLockL2` | any360 |
| memory | xboxkrnl | `KeUnlockL2` | any360 |
| memory | xboxkrnl | `MmAllocatePhysicalMemoryEx` | any360 |
| memory | xboxkrnl | `MmFreePhysicalMemory` | any360 |
| memory | xboxkrnl | `MmGetPhysicalAddress` | any360 |
| memory | xboxkrnl | `MmQueryAddressProtect` | any360 |
| memory | xboxkrnl | `MmQueryAllocationSize` | any360 |
| memory | xboxkrnl | `NtAllocateVirtualMemory` | any360 |
| memory | xboxkrnl | `NtFreeVirtualMemory` | any360 |
| memory | xboxkrnl | `NtQueryVirtualMemory` | any360 |
| memory | xam | `XamAlloc` | any360 |
| memory | xam | `XamFree` | any360 |
| xam | xam | `CurlOpenTitleBackingFile` | any360 |
| xam | xboxkrnl | `ExRegisterTitleTerminateNotification` | any360 |
| xam | xam | `NetDll_WSACleanup` | any360 |
| xam | xam | `NetDll_WSAGetLastError` | any360 |
| xam | xam | `NetDll_WSAStartup` | any360 |
| xam | xam | `NetDll_XNetCleanup` | any360 |
| xam | xam | `NetDll_XNetConnect` | any360 |
| xam | xam | `NetDll_XNetDnsLookup` | any360 |
| xam | xam | `NetDll_XNetDnsRelease` | any360 |
| xam | xam | `NetDll_XNetGetConnectStatus` | stub |
| xam | xam | `NetDll_XNetGetEthernetLinkStatus` | any360 |
| xam | xam | `NetDll_XNetGetTitleXnAddr` | any360 |
| xam | xam | `NetDll_XNetInAddrToString` | any360 |
| xam | xam | `NetDll_XNetQosListen` | any360 |
| xam | xam | `NetDll_XNetQosLookup` | any360 |
| xam | xam | `NetDll_XNetQosRelease` | any360 |
| xam | xam | `NetDll_XNetQosServiceLookup` | any360 |
| xam | xam | `NetDll_XNetRandom` | any360 |
| xam | xam | `NetDll_XNetServerToInAddr` | any360 |
| xam | xam | `NetDll_XNetStartup` | any360 |
| xam | xam | `NetDll_XNetUnregisterInAddr` | any360 |
| xam | xam | `NetDll_XNetXnAddrToInAddr` | any360 |
| xam | xam | `NetDll___WSAFDIsSet` | any360 |
| xam | xam | `NetDll_accept` | any360 |
| xam | xam | `NetDll_bind` | any360 |
| xam | xam | `NetDll_closesocket` | any360 |
| xam | xam | `NetDll_connect` | any360 |
| xam | xam | `NetDll_getsockname` | any360 |
| xam | xam | `NetDll_getsockopt` | any360 |
| xam | xam | `NetDll_inet_addr` | any360 |
| xam | xam | `NetDll_ioctlsocket` | any360 |
| xam | xam | `NetDll_listen` | any360 |
| xam | xam | `NetDll_recv` | any360 |
| xam | xam | `NetDll_recvfrom` | any360 |
| xam | xam | `NetDll_select` | any360 |
| xam | xam | `NetDll_send` | any360 |
| xam | xam | `NetDll_sendto` | any360 |
| xam | xam | `NetDll_setsockopt` | any360 |
| xam | xam | `NetDll_shutdown` | any360 |
| xam | xam | `NetDll_socket` | any360 |
| xam | xam | `XMsgCancelIORequest` | any360 |
| xam | xam | `XMsgInProcessCall` | any360 |
| xam | xam | `XMsgStartIORequest` | any360 |
| xam | xam | `XMsgStartIORequestEx` | any360 |
| xam | xam | `XNetLogonGetTitleID` | any360 |
| xam | xam | `XNotifyGetNext` | any360 |
| xam | xam | `XamContentClose` | any360 |
| xam | xam | `XamContentCreateEnumerator` | any360 |
| xam | xam | `XamContentCreateEx` | any360 |
| xam | xam | `XamContentGetCreator` | any360 |
| xam | xam | `XamContentGetDeviceData` | any360 |
| xam | xam | `XamContentGetDeviceState` | any360 |
| xam | xam | `XamCreateEnumeratorHandle` | any360 |
| xam | xam | `XamEnumerate` | any360 |
| xam | xam | `XamGetPrivateEnumStructureFromHandle` | any360 |
| xam | xam | `XamLoaderGetLaunchData` | any360 |
| xam | xam | `XamLoaderGetLaunchDataSize` | any360 |
| xam | xam | `XamLoaderLaunchTitle` | any360 |
| xam | xam | `XamLoaderSetLaunchData` | any360 |
| xam | xam | `XamLoaderTerminateTitle` | any360 |
| xam | xam | `XamNotifyCreateListener` | any360 |
| xam | xam | `XamSessionCreateHandle` | any360 |
| xam | xam | `XamSessionRefObjByHandle` | any360 |
| xam | xam | `XamShowDeviceSelectorUI` | any360 |
| xam | xam | `XamShowDirtyDiscErrorUI` | any360 |
| xam | xam | `XamShowGameInviteUI` | any360 |
| xam | xam | `XamShowGamerCardUIForXUID` | any360 |
| xam | xam | `XamShowMarketplaceUI` | any360 |
| xam | xam | `XamShowMessageBoxUI` | any360 |
| xam | xam | `XamShowMessageBoxUIEx` | any360 |
| xam | xam | `XamShowPlayerReviewUI` | any360 |
| xam | xam | `XamShowSigninUI` | any360 |
| xam | xam | `XamTaskCloseHandle` | any360 |
| xam | xam | `XamTaskSchedule` | any360 |
| xam | xam | `XamTaskShouldExit` | any360 |
| xam | xam | `XamUserAreUsersFriends` | any360 |
| xam | xam | `XamUserCheckPrivilege` | any360 |
| xam | xam | `XamUserCreateStatsEnumerator` | any360 |
| xam | xam | `XamUserGetName` | any360 |
| xam | xam | `XamUserGetSigninInfo` | any360 |
| xam | xam | `XamUserGetSigninState` | any360 |
| xam | xam | `XamUserGetXUID` | any360 |
| xam | xam | `XamUserReadProfileSettings` | any360 |
| xam | xboxkrnl | `XexCheckExecutablePrivilege` | any360 |
| xam | xboxkrnl | `XexGetModuleHandle` | any360 |
| xam | xboxkrnl | `XexGetProcedureAddress` | any360 |
| xam | xboxkrnl | `XexLoadImageHeaders` | any360 |
| input | xam | `XamInputGetCapabilities` | any360 |
| input | xam | `XamInputGetKeystrokeEx` | any360 |
| input | xam | `XamInputGetState` | any360 |
| input | xam | `XamInputSetState` | any360 |
| audio | xboxkrnl | `XAudioGetVoiceCategoryVolume` | any360 |
| audio | xboxkrnl | `XAudioGetVoiceCategoryVolumeChangeMask` | any360 |
| audio | xboxkrnl | `XAudioRegisterRenderDriverClient` | any360 |
| audio | xboxkrnl | `XAudioSubmitRenderDriverFrame` | any360 |
| audio | xboxkrnl | `XAudioUnregisterRenderDriverClient` | any360 |
| audio | xboxkrnl | `XMACreateContext` | any360 |
| audio | xboxkrnl | `XMADisableContext` | any360 |
| audio | xboxkrnl | `XMAEnableContext` | any360 |
| audio | xboxkrnl | `XMAGetInputBufferReadOffset` | any360 |
| audio | xboxkrnl | `XMAGetOutputBufferReadOffset` | any360 |
| audio | xboxkrnl | `XMAGetOutputBufferWriteOffset` | any360 |
| audio | xboxkrnl | `XMAInitializeContext` | any360 |
| audio | xboxkrnl | `XMAIsInputBuffer0Valid` | any360 |
| audio | xboxkrnl | `XMAIsInputBuffer1Valid` | any360 |
| audio | xboxkrnl | `XMAIsOutputBufferValid` | any360 |
| audio | xboxkrnl | `XMAReleaseContext` | any360 |
| audio | xboxkrnl | `XMASetInputBuffer0Valid` | any360 |
| audio | xboxkrnl | `XMASetInputBuffer1Valid` | any360 |
| audio | xboxkrnl | `XMASetInputBufferReadOffset` | any360 |
| audio | xboxkrnl | `XMASetOutputBufferReadOffset` | any360 |
| audio | xboxkrnl | `XMASetOutputBufferValid` | any360 |
| video | xboxkrnl | `VdCallGraphicsNotificationRoutines` | any360 |
| video | xboxkrnl | `VdEnableDisableClockGating` | unbound |
| video | xboxkrnl | `VdEnableRingBufferRPtrWriteBack` | any360 |
| video | xboxkrnl | `VdGetCurrentDisplayGamma` | unbound |
| video | xboxkrnl | `VdGetCurrentDisplayInformation` | unbound |
| video | xboxkrnl | `VdGetSystemCommandBuffer` | any360 |
| video | xboxkrnl | `VdInitializeEngines` | any360 |
| video | xboxkrnl | `VdInitializeRingBuffer` | any360 |
| video | xboxkrnl | `VdInitializeScalerCommandBuffer` | any360 |
| video | xboxkrnl | `VdIsHSIOTrainingSucceeded` | unbound |
| video | xboxkrnl | `VdPersistDisplay` | unbound |
| video | xboxkrnl | `VdQueryVideoFlags` | unbound |
| video | xboxkrnl | `VdQueryVideoMode` | unbound |
| video | xboxkrnl | `VdRetrainEDRAM` | unbound |
| video | xboxkrnl | `VdRetrainEDRAMWorker` | unbound |
| video | xboxkrnl | `VdSetDisplayMode` | unbound |
| video | xboxkrnl | `VdSetGraphicsInterruptCallback` | any360 |
| video | xboxkrnl | `VdSetSystemCommandBufferGpuIdentifierAddress` | any360 |
| video | xboxkrnl | `VdShutdownEngines` | any360 |
| video | xboxkrnl | `VdSwap` | any360 |
| video | xam | `XGetVideoMode` | unbound |

</details>

## Graphics

What `any360::gfx` handles of the Xbox 360 GPU (the same for every title; a title uses a part of it). In this title: by default (`--any360_gpu=false` for ReXGlue's GPU).

| Family | Native | Not yet | Total |
|---|---|---|---|
| command processor | 43 | 0 | 43 |
| primitive types | 11 | 0 | 11 |
| render features | 55 | 0 | 55 |
| render target formats | 14 | 0 | 14 |
| shader ALU scalar | 50 | 0 | 50 |
| shader ALU vector | 30 | 0 | 30 |
| shader control flow | 16 | 0 | 16 |
| shader fetch | 9 | 0 | 9 |
| texture formats | 42 | 1 | 43 |
| vertex formats | 15 | 0 | 15 |

## Game code

Every function of the executable by module (named address ranges; the rest by 1 MB area until symbol recovery names them). **native**: rewritten: bound to C++. **verified**: checked against the original in the sandbox. **library**: SDK code, replaced as a unit by Any360. **middleware**: third-party engine code (physics, AI, video ...): kept or relinked, not rewritten. **recompiled**: recompiled PowerPC, still to rewrite.

| Module | Kind | Functions | Instructions | Native | Verified | Still recompiled | Native share |
|---|---|---|---|---|---|---|---|
| code 821xxxxx | game | 3,793 | 255,387 | 0 | 0 | 3,793 | 0% |
| code 823xxxxx | game | 4,737 | 254,618 | 0 | 0 | 4,737 | 0% |
| code 822xxxxx | game | 4,301 | 219,997 | 0 | 0 | 4,301 | 0% |
| code 824xxxxx | game | 4,530 | 219,483 | 0 | 0 | 4,530 | 0% |
| FMOD Ex 4.12 (with Ogg Vorbis) | middleware | 1,867 | 170,876 | 0 | 0 | 1,867 | 0% |
| code 825xxxxx | game | 2,851 | 142,363 | 0 | 0 | 2,851 | 0% |
| code 826xxxxx | game | 2,237 | 82,408 | 0 | 0 | 2,237 | 0% |
| GameSpy SDK (GP, Sake, competition, transport) | middleware | 1,214 | 64,800 | 0 | 0 | 1,214 | 0% |
| XDK D3DX and XGraphics (shader compiler) | library | 404 | 54,178 | 0 | 0 | 404 | 0% |
| code 820xxxxx | game | 473 | 48,354 | 0 | 0 | 473 | 0% |
| XDK audio (XAudio, XMA) | library | 479 | 33,544 | 3 | 0 | 476 | 0.6% |
| XDK D3D runtime | library | 558 | 30,435 | 38 | 0 | 520 | 6.8% |
| XAPI (Win32 layer over the kernel and XAM) | library | 356 | 22,416 | 4 | 0 | 352 | 1.1% |
| libpng 1.2 and zlib 1.2.3 | middleware | 236 | 21,779 | 0 | 0 | 236 | 0% |
| Massive (in-game advertising) | middleware | 471 | 21,709 | 0 | 0 | 471 | 0% |
| code 827xxxxx | game | 486 | 20,818 | 0 | 0 | 486 | 0% |
| C runtime (CRT) | library | 371 | 20,324 | 13 | 0 | 358 | 3.5% |
| Lua 5.1 (VM, parser, standard libraries) | middleware | 344 | 19,635 | 0 | 0 | 344 | 0% |
| XDK Xbox Live and voice (XOnline, XHV) | library | 281 | 17,623 | 0 | 0 | 281 | 0% |
| Bink video | middleware | 110 | 14,383 | 0 | 0 | 110 | 0% |
| Lua 5.1 | middleware | 104 | 6,216 | 0 | 0 | 104 | 0% |
| Lua 5.1 (API, auxiliary library, base library) | middleware | 99 | 3,013 | 0 | 0 | 99 | 0% |
| zlib 1.2.3 | library | 20 | 2,599 | 0 | 0 | 20 | 0% |
| zlib 1.2.3 (inflate, for the title's file packs) | middleware | 1 | 1,544 | 0 | 0 | 1 | 0% |
| library functions among the game code | library | 5 | 658 | 1 | 0 | 4 | 20% |

<details><summary>The 59 rewritten functions</summary>

| Address | Module | Instructions | Handler | File |
|---|---|---|---|---|
| `8224BE28` | XAPI (Win32 layer over the kernel and XAM) | 183 | `XMemCpy` | xdk_natives.cpp |
| `8224C590` | XAPI (Win32 layer over the kernel and XAM) | 107 | `XMemSet` | xdk_natives.cpp |
| `8224CFD8` | XAPI (Win32 layer over the kernel and XAM) | 6 | `XapiSetLastError` | xdk_natives.cpp |
| `8224D028` | XAPI (Win32 layer over the kernel and XAM) | 8 | `XapiGetLastError` | xdk_natives.cpp |
| `82251DD0` | XDK D3D runtime | 35 | `D3dState` | xdk_natives.cpp |
| `822525A0` | XDK D3D runtime | 29 | `ResourceAddRefOrOriginal` | xdk_natives.cpp |
| `82252618` | XDK D3D runtime | 32 | `ResourceReleaseOrOriginal` | xdk_natives.cpp |
| `82252818` | XDK D3D runtime | 4 | `D3dState` | xdk_natives.cpp |
| `82253178` | XDK D3D runtime | 38 | `D3dState` | xdk_natives.cpp |
| `82253350` | XDK D3D runtime | 38 | `D3dState` | xdk_natives.cpp |
| `82257958` | XDK D3D runtime | 45 | `D3dGpuWaitStep` | xdk_natives.cpp |
| `82258230` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82258260` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82258290` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `822582C8` | XDK D3D runtime | 32 | `D3dState` | xdk_natives.cpp |
| `82258658` | XDK D3D runtime | 33 | `D3dState` | xdk_natives.cpp |
| `82258750` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82258998` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `822589C8` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `82258A40` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `82258A78` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82258AA8` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `82258AE0` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `82258B18` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82258B48` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82258B78` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `82258BB0` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `82258BE8` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82258EA0` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `822590F8` | XDK D3D runtime | 8 | `D3dState` | xdk_natives.cpp |
| `82259208` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82259458` | XDK D3D runtime | 16 | `D3dState` | xdk_natives.cpp |
| `822597E8` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82259818` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82259840` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82259870` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `822599F8` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82259A28` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82259A58` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82259A88` | XDK D3D runtime | 5 | `D3dState` | xdk_natives.cpp |
| `8225CAC8` | XDK D3D runtime | 48 | `D3dDirtyWords` | xdk_natives.cpp |
| `82260DA0` | XDK D3D runtime | 5 | `D3dState` | xdk_natives.cpp |
| `8257BDA0` | library functions among the game code | 172 | `CrtMemset` | xdk_natives.cpp |
| `8257C560` | C runtime (CRT) | 23 | `CrtStrncpy` | xdk_natives.cpp |
| `8257C6A8` | C runtime (CRT) | 76 | `CrtAtan2` | xdk_natives.cpp |
| `8257C7D8` | C runtime (CRT) | 56 | `CrtSin` | xdk_natives.cpp |
| `8257C8B8` | C runtime (CRT) | 56 | `CrtCos` | xdk_natives.cpp |
| `8257E4B0` | C runtime (CRT) | 22 | `CrtStrrchr` | xdk_natives.cpp |
| `8257E628` | C runtime (CRT) | 9 | `CrtWcslen` | xdk_natives.cpp |
| `8257E6B0` | C runtime (CRT) | 23 | `CrtWcsncpy` | xdk_natives.cpp |
| `8257E8F8` | C runtime (CRT) | 17 | `CrtWcscmp` | xdk_natives.cpp |
| `8257E9C0` | C runtime (CRT) | 6 | `CrtTolower` | xdk_natives.cpp |
| `8257EC00` | C runtime (CRT) | 15 | `CrtStrchr` | xdk_natives.cpp |
| `82580678` | C runtime (CRT) | 19 | `CrtStrncat` | xdk_natives.cpp |
| `82586940` | C runtime (CRT) | 6 | `CrtGetExp` | xdk_natives.cpp |
| `8258F980` | C runtime (CRT) | 18 | `CrtMbtowc` | xdk_natives.cpp |
| `8275DD78` | XDK audio (XAudio, XMA) | 1497 | `ANY360_XDK_BIND_XAUDIO_I3DL2` | xdk_natives.cpp |
| `82760860` | XDK audio (XAudio, XMA) | 58 | `ANY360_XDK_BIND_XAUDIO_MIX_RAMP` | xdk_natives.cpp |
| `82760980` | XDK audio (XAudio, XMA) | 224 | `ANY360_XDK_BIND_XAUDIO_MIX` | xdk_natives.cpp |

</details>

## Host

Any360's own steps towards hosting a title without ReXGlue's runtime ([Any360 README](https://github.com/GaetanVigner/Any360#state)).

| Step | What | State |
|---|---|---|
| 9 | no call reaching the runtime: every path, the raw hard drive devices, the profile defaults on `any360::sys` | done (Crackdown; the host stays ReXGlue's until step 13) |
| 10 | a second title (The Simpsons Game) on the full system binding | done (all groups, levels, saves, sound, gamepad) |
| 11 | third and fourth titles (Test Drive Unlimited, Sonic 06) | partial: Test Drive Unlimited boots to its title screen with all eight groups on `any360::sys` and no call reaching the runtime; gameplay, saves and sound not checked yet; Sonic 06 not started |
| 12 | paths no title took yet: `XMA*` decoding, STFS packages, several users, guide UIs, Live offline, xbdm | partial: 850 of 2,914 exports native with scenario tests; the reference stubs sorted ([docs/SYS_STUBS.md](https://github.com/GaetanVigner/Any360/blob/main/docs/SYS_STUBS.md)): none left to implement, all 114 Xenia stubs too answered natively (avatars, media, profile and user, content, information, Kinect, settings and others, guide screens, modules, input, network and notifications, the SMC and the last ones) (2 object and module calls, 10 content, network, callback and thread look-up calls, 9 language, memory, Xapi, IPTV and LZX decompression calls, 24 cryptography and key calls, 14 Win32 forms, 19 XAM information calls, 11 kernel calls, 16 guide and Kinect calls and 17 profile calls done), 255 debug only, 1,799 never seen |
| 13 | Any360's own host: XEX loader, address space, threads, guest dispatch, MMIO, devices | not started |
| 14 | the platform layer: window, input, audio, presenter on Windows and Linux (Steam Deck) | partial: SDL3 audio output only |
| 15 | graphics through `any360::gfx` only, no `rexgpu-xenos` | partial: three titles draw through `any360::gfx`, the GPU session's plan in [docs/GFX.md](https://github.com/GaetanVigner/Any360/blob/main/docs/GFX.md) |
| 16 | porting a new title: a converter served from GitHub (as AnyPS5) and built into the cross-platform launcher, from a XEX to a running build with no title-specific code in Any360 | not started |
