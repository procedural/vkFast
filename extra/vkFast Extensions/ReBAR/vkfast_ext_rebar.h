#pragma once

#include "../../../vkfast.h"
#include "../../../vkfast_ex.h"
#include "../../../vkfast_ids.h"

typedef struct VfeReBARMallocShared {
  unsigned char *      base;
  RedArray             array;
  RedHandleMemory      memory;
  uint64_t             bytesCount;
  RedStructMemberArray storageRaw;

  #if defined(VFE_REBAR_IMPLEMENTATION_EMULATE)
  // NOTE(Constantine):
  // vfeReBARMallocShared() sets base to Upload pointer, sets uploadPtr to Upload pointer, sets readbackPtr to NULL, sets needsToCopyFromBasePtr to 0.
  // vfeEmuReBARMallocSharedReadbackOnly() sets base to Readback pointer, sets uploadPtr to NULL, sets readbackPtr to Readback pointer, sets needsToCopyFromBasePtr to 0.
  // vfeEmuReBARMallocSharedWithReadback() sets base to Malloc pointer, sets uploadPtr to Upload pointer, sets readbackPtr to Readback pointer, sets needsToCopyFromBasePtr to 1.
  unsigned char *      uploadPtr;
  unsigned char *      readbackPtr;
  RedBool32            needsToCopyFromBasePtr;

  RedArray             arrayUpload;
  RedHandleMemory      memoryUpload;

  RedArray             arrayReadback;
  RedHandleMemory      memoryReadback;
  #endif
} VfeReBARMallocShared;

#if !defined(VFE_REBAR_API_NON_STATIC) && !defined(ALL_API_NON_STATIC)
#define VFE_REBAR_API_PRE  static
#define VFE_REBAR_API_POST
#define VFE_REBAR_IMPLEMENTATION
#endif

npf(VFE_REBAR_API_PRE void     VFE_REBAR_API_POST, vfeReBARGetMemoryBudget,       gpu_handle_context_t,context, RedMemoryBudget *,outMemoryBudget);
npf(VFE_REBAR_API_PRE uint64_t VFE_REBAR_API_POST, vfeReBARGetMaxStorageRawRange, gpu_handle_context_t,context);
npf(VFE_REBAR_API_PRE void *   VFE_REBAR_API_POST, vfeReBARMallocShared,          gpu_handle_context_t,context, uint64_t,bytesCount, VfeReBARMallocShared *,outHandles);
npf(VFE_REBAR_API_PRE void *   VFE_REBAR_API_POST, vfeReBARMallocSharedFL,        gpu_handle_context_t,context, uint64_t,bytesCount, VfeReBARMallocShared *,outHandles, const char *,optionalFile, int,optionalLine);
npf(VFE_REBAR_API_PRE void     VFE_REBAR_API_POST, vfeReBARFreeShared,            gpu_handle_context_t,context, VfeReBARMallocShared *,handles);
npf(VFE_REBAR_API_PRE void     VFE_REBAR_API_POST, vfeReBARGetStorageRaw,         gpu_handle_context_t,context, VfeReBARMallocShared *,handles, unsigned char *,pointerStart, uint64_t,bytesCount, RedStructMemberArray *,outStorageRaw);
npf(VFE_REBAR_API_PRE void     VFE_REBAR_API_POST, vfeReBARGetStorageRawFL,       gpu_handle_context_t,context, VfeReBARMallocShared *,handles, unsigned char *,pointerStart, uint64_t,bytesCount, RedStructMemberArray *,outStorageRaw, const char *,optionalFile, int,optionalLine);

// NOTE(Constantine)(Dec 5, 2026): Emulation-related ReBAR procedures for dGPUs that don't support ReBAR feature:

npf(VFE_REBAR_API_PRE void *   VFE_REBAR_API_POST, vfeEmuReBARMallocSharedReadbackOnly,   gpu_handle_context_t,context, uint64_t,bytesCount, VfeReBARMallocShared *,outHandles);
npf(VFE_REBAR_API_PRE void *   VFE_REBAR_API_POST, vfeEmuReBARMallocSharedReadbackOnlyFL, gpu_handle_context_t,context, uint64_t,bytesCount, VfeReBARMallocShared *,outHandles, const char *,optionalFile, int,optionalLine);
npf(VFE_REBAR_API_PRE void *   VFE_REBAR_API_POST, vfeEmuReBARMallocSharedWithReadback,   gpu_handle_context_t,context, uint64_t,bytesCount, VfeReBARMallocShared *,outHandles);
npf(VFE_REBAR_API_PRE void *   VFE_REBAR_API_POST, vfeEmuReBARMallocSharedWithReadbackFL, gpu_handle_context_t,context, uint64_t,bytesCount, VfeReBARMallocShared *,outHandles, const char *,optionalFile, int,optionalLine);

npf(VFE_REBAR_API_PRE void     VFE_REBAR_API_POST, vfeEmuReBARUpload,             gpu_handle_context_t,context, VfeReBARMallocShared *,handles, unsigned char *,pointerStart, uint64_t,bytesCount);
npf(VFE_REBAR_API_PRE void     VFE_REBAR_API_POST, vfeEmuReBARUploadFL,           gpu_handle_context_t,context, VfeReBARMallocShared *,handles, unsigned char *,pointerStart, uint64_t,bytesCount, const char *,optionalFile, int,optionalLine);
npf(VFE_REBAR_API_PRE void     VFE_REBAR_API_POST, vfeEmuReBARReadback,           gpu_handle_context_t,context, VfeReBARMallocShared *,handles, unsigned char *,pointerStart, uint64_t,bytesCount);
npf(VFE_REBAR_API_PRE void     VFE_REBAR_API_POST, vfeEmuReBARReadbackFL,         gpu_handle_context_t,context, VfeReBARMallocShared *,handles, unsigned char *,pointerStart, uint64_t,bytesCount, const char *,optionalFile, int,optionalLine);

npf(VFE_REBAR_API_PRE uint64_t VFE_REBAR_API_POST, vfeEmuReBARUploadBatch,        gpu_handle_context_t,context, VfeReBARMallocShared *,handles, unsigned char *,pointerStart, uint64_t,bytesCount);
npf(VFE_REBAR_API_PRE uint64_t VFE_REBAR_API_POST, vfeEmuReBARUploadBatchFL,      gpu_handle_context_t,context, VfeReBARMallocShared *,handles, unsigned char *,pointerStart, uint64_t,bytesCount, const char *,optionalFile, int,optionalLine);
npf(VFE_REBAR_API_PRE uint64_t VFE_REBAR_API_POST, vfeEmuReBARReadbackBatch,      gpu_handle_context_t,context, VfeReBARMallocShared *,handles, unsigned char *,pointerStart, uint64_t,bytesCount);
npf(VFE_REBAR_API_PRE uint64_t VFE_REBAR_API_POST, vfeEmuReBARReadbackBatchFL,    gpu_handle_context_t,context, VfeReBARMallocShared *,handles, unsigned char *,pointerStart, uint64_t,bytesCount, const char *,optionalFile, int,optionalLine);

#ifdef VFE_REBAR_IMPLEMENTATION

VFE_REBAR_API_PRE void VFE_REBAR_API_POST vfeReBARGetMemoryBudget(gpu_handle_context_t context, RedMemoryBudget * outMemoryBudget) {
  const char * optionalFile = NULL;
  int optionalLine = 0;

  vf_handle_context_t * vkfast = (vf_handle_context_t *)(void *)context;

  RedMemoryBudget defaults = {0};
  defaults.setTo1000237000 = 1000237000;
  defaults.setTo0          = 0;
  outMemoryBudget[0] = defaults;

  if (vkfast->gpuInfo->supportsMemoryGetBudget == 1) {
    np(redMemoryGetBudget,
      context, vkfast->context,
      gpu, vkfast->gpu,
      outMemoryBudget, outMemoryBudget,
      outStatuses, NULL,
      optionalFile, optionalFile,
      optionalLine, optionalLine,
      optionalUserData, NULL
    );
  }
}

VFE_REBAR_API_PRE uint64_t VFE_REBAR_API_POST vfeReBARGetMaxStorageRawRange(gpu_handle_context_t context) {
  vf_handle_context_t * vkfast = (vf_handle_context_t *)(void *)context;
  return (uint64_t)vkfast->gpuInfo->maxArrayRORWStructMemberRangeBytesCount;
}


VFE_REBAR_API_PRE void VFE_REBAR_API_POST vfeReBARGetStorageRawFL(gpu_handle_context_t context, VfeReBARMallocShared * handles, unsigned char * pointerStart, uint64_t bytesCount, RedStructMemberArray * outStorageRaw, const char * optionalFile, int optionalLine) {
  vf_handle_context_t * vkfast = (vf_handle_context_t *)(void *)context;

  RedHandleGpu gpu = vkfast->gpu;

  uint64_t bytesFirst = 0;
  {
    if (pointerStart == NULL) {
      pointerStart = handles->base;
    }

    REDGPU_2_EXPECTWG(pointerStart >= handles->base);

    if (bytesCount == 0) {
      // Filling
      // RedStructMemberArray;
      outStorageRaw->array = handles->array.handle;
      outStorageRaw->arrayRangeBytesFirst = 0;
      outStorageRaw->arrayRangeBytesCount = 0;
      return;
    }

    bytesFirst = pointerStart - handles->base;
    if (bytesCount == (uint64_t)-1) {
      bytesCount = handles->bytesCount - bytesFirst;
    }

    REDGPU_2_EXPECTWG((bytesFirst + bytesCount) <= handles->bytesCount);
  }

  // Filling
  // RedStructMemberArray;
  outStorageRaw->array = handles->array.handle;
  outStorageRaw->arrayRangeBytesFirst = bytesFirst;
  outStorageRaw->arrayRangeBytesCount = bytesCount;
}

VFE_REBAR_API_PRE void VFE_REBAR_API_POST vfeReBARGetStorageRaw(gpu_handle_context_t context, VfeReBARMallocShared * handles, unsigned char * pointerStart, uint64_t bytesCount, RedStructMemberArray * outStorageRaw) {
  vfeReBARGetStorageRawFL(context, handles, pointerStart, bytesCount, outStorageRaw, NULL, 0);
}

#if !defined(VFE_REBAR_IMPLEMENTATION_EMULATE)
VFE_REBAR_API_PRE void * VFE_REBAR_API_POST vfeReBARMallocSharedFL(gpu_handle_context_t context, uint64_t bytesCount, VfeReBARMallocShared * outHandles, const char * optionalFile, int optionalLine) {
  vf_handle_context_t * vkfast = (vf_handle_context_t *)(void *)context;

  RedHandleGpu gpu = vkfast->gpu;

  REDGPU_2_EXPECTWG(!"vfeReBARMallocShared() expects input bytesCount > 0" || bytesCount > 0);

  RedArray array = {0};
  {
    np(redCreateArray,
      context, vkfast->context,
      gpu, vkfast->gpu,
      handleName, NULL,
      type, RED_ARRAY_TYPE_ARRAY_RW,
      bytesCount, bytesCount,
      structuredBufferElementBytesCount, 0,
      restrictToAccess, 0,
      initialQueueFamilyIndex, vkfast->gpuInfo->queuesCount > 1 ? -1 : (unsigned)vkfast->gpuInfo->queuesFamilyIndex[vkfast->mainQueueFamilyIndex],
      dedicate, 0,
      outArray, &array,
      outStatuses, NULL,
      optionalFile, optionalFile,
      optionalLine, optionalLine,
      optionalUserData, NULL
    );
    REDGPU_2_EXPECTWG(array.handle != NULL);
    // NOTE(Constantine)(Jan 01, 2027): Comment the line below for LLVMpipe Vulkan driver.
    //REDGPU_2_EXPECTWG((array.memoryBytesCount - (bytesCount + REDGPU_2_BYTES_TO_NEXT_ALIGNMENT_BOUNDARY(bytesCount, array.memoryBytesAlignment))) == 0);
  }

  const uint64_t minAllowedBytesCount = 1024ULL * 1024*1024; // NOTE(Constantine): Requiring 1024 MB of ReBAR VRAM minimum.
  unsigned pickedMemoryTypeIndexReBAR = -1;
  if (vkfast->gpuInfo->gpuType == RED_GPU_TYPE_DISCRETE) {
    pickedMemoryTypeIndexReBAR = red2MemoryTypeIndexPickFirstReBARdGpu(vkfast->gpuInfo, array.memoryTypesSupported, minAllowedBytesCount);
  } else {
    pickedMemoryTypeIndexReBAR = red2MemoryTypeIndexPickFirstReBARiGpu(vkfast->gpuInfo, array.memoryTypesSupported, minAllowedBytesCount);
  }
  REDGPU_2_EXPECTWG(!"Memory type index pick fail" || (pickedMemoryTypeIndexReBAR != -1));

  RedHandleMemory memory = NULL;
  np(redMemoryAllocate,
    context, vkfast->context,
    gpu, vkfast->gpu,
    handleName, NULL,
    bytesCount, array.memoryBytesCount,
    memoryTypeIndex, pickedMemoryTypeIndexReBAR,
    dedicateToArray, NULL,
    dedicateToImage, NULL,
    memoryBitflags, 0,
    outMemory, &memory,
    outStatuses, NULL,
    optionalFile, optionalFile,
    optionalLine, optionalLine,
    optionalUserData, NULL
  );
  REDGPU_2_EXPECTWG(memory != NULL);

  RedMemoryArray memoryArray = {0};
  memoryArray.setTo1000157000  = 1000157000;
  memoryArray.setTo0           = 0;
  memoryArray.array            = array.handle;
  memoryArray.memory           = memory;
  memoryArray.memoryBytesFirst = 0;
  RedStatuses opstatuses = {(RedStatus)0};
  np(redMemorySet,
    context, vkfast->context,
    gpu, vkfast->gpu,
    memoryArraysCount, 1,
    memoryArrays, &memoryArray,
    memoryImagesCount, 0,
    memoryImages, NULL,
    outStatuses, &opstatuses,
    optionalFile, optionalFile,
    optionalLine, optionalLine,
    optionalUserData, NULL
  );
  REDGPU_2_EXPECTWG(opstatuses.statusError == RED_STATUS_SUCCESS);

  void * volatilePointerReBAR = NULL;
  np(redMemoryMap,
    context, vkfast->context,
    gpu, vkfast->gpu,
    mappableMemory, memory,
    mappableMemoryBytesFirst, 0,
    mappableMemoryBytesCount, bytesCount,
    outVolatilePointer, &volatilePointerReBAR,
    outStatuses, NULL,
    optionalFile, optionalFile,
    optionalLine, optionalLine,
    optionalUserData, NULL
  );
  REDGPU_2_EXPECTWG(volatilePointerReBAR != NULL);

  REDGPU_2_EXPECTWG(outHandles != NULL);
  // Filling
  // VfeReBARMallocShared;
  outHandles->base       = (unsigned char *)volatilePointerReBAR;
  outHandles->array      = array;
  outHandles->memory     = memory;
  outHandles->bytesCount = bytesCount;
  vfeReBARGetStorageRawFL(context, outHandles, NULL, -1, &outHandles->storageRaw, optionalFile, optionalLine);

  return volatilePointerReBAR;
}

VFE_REBAR_API_PRE void * VFE_REBAR_API_POST vfeReBARMallocShared(gpu_handle_context_t context, uint64_t bytesCount, VfeReBARMallocShared * outHandles) {
  return vfeReBARMallocSharedFL(context, bytesCount, outHandles, NULL, 0);
}

VFE_REBAR_API_PRE void VFE_REBAR_API_POST vfeReBARFreeShared(gpu_handle_context_t context, VfeReBARMallocShared * handles) {
  const char * optionalFile = NULL;
  int optionalLine = 0;

  vf_handle_context_t * vkfast = (vf_handle_context_t *)(void *)context;

  if (handles->memory != NULL) {
    np(redMemoryUnmap,
      context, vkfast->context,
      gpu, vkfast->gpu,
      mappableMemory, handles->memory,
      optionalFile, optionalFile,
      optionalLine, optionalLine,
      optionalUserData, NULL
    );
  }
  np(red2DestroyHandle,
    context, vkfast->context,
    gpu, vkfast->gpu,
    handleType, RED_HANDLE_TYPE_ARRAY,
    handle, handles->array.handle,
    optionalHandle2, NULL,
    optionalFile, optionalFile,
    optionalLine, optionalLine,
    optionalUserData, NULL
  );
  np(red2DestroyHandle,
    context, vkfast->context,
    gpu, vkfast->gpu,
    handleType, RED_HANDLE_TYPE_MEMORY,
    handle, handles->memory,
    optionalHandle2, NULL,
    optionalFile, optionalFile,
    optionalLine, optionalLine,
    optionalUserData, NULL
  );
}

// NOTE(Constantine)(Dec 5, 2026): Emulation-related ReBAR procedures for dGPUs that don't support ReBAR feature:

VFE_REBAR_API_PRE void * VFE_REBAR_API_POST vfeEmuReBARMallocSharedReadbackOnlyFL(gpu_handle_context_t context, uint64_t bytesCount, VfeReBARMallocShared * outHandles, const char * optionalFile, int optionalLine) {
  return vfeReBARMallocSharedFL(context, bytesCount, outHandles, optionalFile, optionalLine);
}

VFE_REBAR_API_PRE void * VFE_REBAR_API_POST vfeEmuReBARMallocSharedReadbackOnly(gpu_handle_context_t context, uint64_t bytesCount, VfeReBARMallocShared * outHandles) {
  return vfeEmuReBARMallocSharedReadbackOnlyFL(context, bytesCount, outHandles, NULL, 0);
}

VFE_REBAR_API_PRE void * VFE_REBAR_API_POST vfeEmuReBARMallocSharedWithReadbackFL(gpu_handle_context_t context, uint64_t bytesCount, VfeReBARMallocShared * outHandles, const char * optionalFile, int optionalLine) {
  return vfeReBARMallocSharedFL(context, bytesCount, outHandles, optionalFile, optionalLine);
}

VFE_REBAR_API_PRE void * VFE_REBAR_API_POST vfeEmuReBARMallocSharedWithReadback(gpu_handle_context_t context, uint64_t bytesCount, VfeReBARMallocShared * outHandles) {
  return vfeEmuReBARMallocSharedWithReadbackFL(context, bytesCount, outHandles, NULL, 0);
}

VFE_REBAR_API_PRE void VFE_REBAR_API_POST vfeEmuReBARUploadFL(gpu_handle_context_t context, VfeReBARMallocShared * handles, unsigned char * pointerStart, uint64_t bytesCount, const char * optionalFile, int optionalLine) {
  volatile int _ = 0; // No-op.
}

VFE_REBAR_API_PRE void VFE_REBAR_API_POST vfeEmuReBARUpload(gpu_handle_context_t context, VfeReBARMallocShared * handles, unsigned char * pointerStart, uint64_t bytesCount) {
  vfeEmuReBARUploadFL(context, handles, pointerStart, bytesCount, NULL, 0);
}

VFE_REBAR_API_PRE void VFE_REBAR_API_POST vfeEmuReBARReadbackFL(gpu_handle_context_t context, VfeReBARMallocShared * handles, unsigned char * pointerStart, uint64_t bytesCount, const char * optionalFile, int optionalLine) {
  volatile int _ = 0; // No-op.
}

VFE_REBAR_API_PRE void VFE_REBAR_API_POST vfeEmuReBARReadback(gpu_handle_context_t context, VfeReBARMallocShared * handles, unsigned char * pointerStart, uint64_t bytesCount) {
  vfeEmuReBARReadbackFL(context, handles, pointerStart, bytesCount, NULL, 0);
}

VFE_REBAR_API_PRE uint64_t VFE_REBAR_API_POST vfeEmuReBARUploadBatchFL(gpu_handle_context_t context, VfeReBARMallocShared * handles, unsigned char * pointerStart, uint64_t bytesCount, const char * optionalFile, int optionalLine) {
  return 0;
}

VFE_REBAR_API_PRE uint64_t VFE_REBAR_API_POST vfeEmuReBARUploadBatch(gpu_handle_context_t context, VfeReBARMallocShared * handles, unsigned char * pointerStart, uint64_t bytesCount) {
  return vfeEmuReBARUploadBatchFL(context, handles, pointerStart, bytesCount, NULL, 0);
}

VFE_REBAR_API_PRE uint64_t VFE_REBAR_API_POST vfeEmuReBARReadbackBatchFL(gpu_handle_context_t context, VfeReBARMallocShared * handles, unsigned char * pointerStart, uint64_t bytesCount, const char * optionalFile, int optionalLine) {
  return 0;
}

VFE_REBAR_API_PRE uint64_t VFE_REBAR_API_POST vfeEmuReBARReadbackBatch(gpu_handle_context_t context, VfeReBARMallocShared * handles, unsigned char * pointerStart, uint64_t bytesCount) {
  return vfeEmuReBARReadbackBatchFL(context, handles, pointerStart, bytesCount, NULL, 0);
}
#endif // #if !defined(VFE_REBAR_IMPLEMENTATION_EMULATE)

#if defined(VFE_REBAR_IMPLEMENTATION_EMULATE)
  #include "vkfast_ext_emu_rebar.inl"
#endif

#endif // #ifdef VFE_REBAR_IMPLEMENTATION
