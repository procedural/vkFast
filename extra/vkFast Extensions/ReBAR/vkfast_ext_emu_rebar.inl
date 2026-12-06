static void vfeEmuReBARInternalFillMemoryTypeIsSupportedArray(unsigned resourceMemoryTypesSupported, unsigned char * outMemoryTypeIsSupportedArrayOf32) {
  outMemoryTypeIsSupportedArrayOf32[0]  = (resourceMemoryTypesSupported & REDGPU_B32(0000,0000,0000,0000,0000,0000,0000,0001)) == 0 ? 0 : 1;
  outMemoryTypeIsSupportedArrayOf32[1]  = (resourceMemoryTypesSupported & REDGPU_B32(0000,0000,0000,0000,0000,0000,0000,0010)) == 0 ? 0 : 1;
  outMemoryTypeIsSupportedArrayOf32[2]  = (resourceMemoryTypesSupported & REDGPU_B32(0000,0000,0000,0000,0000,0000,0000,0100)) == 0 ? 0 : 1;
  outMemoryTypeIsSupportedArrayOf32[3]  = (resourceMemoryTypesSupported & REDGPU_B32(0000,0000,0000,0000,0000,0000,0000,1000)) == 0 ? 0 : 1;
  outMemoryTypeIsSupportedArrayOf32[4]  = (resourceMemoryTypesSupported & REDGPU_B32(0000,0000,0000,0000,0000,0000,0001,0000)) == 0 ? 0 : 1;
  outMemoryTypeIsSupportedArrayOf32[5]  = (resourceMemoryTypesSupported & REDGPU_B32(0000,0000,0000,0000,0000,0000,0010,0000)) == 0 ? 0 : 1;
  outMemoryTypeIsSupportedArrayOf32[6]  = (resourceMemoryTypesSupported & REDGPU_B32(0000,0000,0000,0000,0000,0000,0100,0000)) == 0 ? 0 : 1;
  outMemoryTypeIsSupportedArrayOf32[7]  = (resourceMemoryTypesSupported & REDGPU_B32(0000,0000,0000,0000,0000,0000,1000,0000)) == 0 ? 0 : 1;
  outMemoryTypeIsSupportedArrayOf32[8]  = (resourceMemoryTypesSupported & REDGPU_B32(0000,0000,0000,0000,0000,0001,0000,0000)) == 0 ? 0 : 1;
  outMemoryTypeIsSupportedArrayOf32[9]  = (resourceMemoryTypesSupported & REDGPU_B32(0000,0000,0000,0000,0000,0010,0000,0000)) == 0 ? 0 : 1;
  outMemoryTypeIsSupportedArrayOf32[10] = (resourceMemoryTypesSupported & REDGPU_B32(0000,0000,0000,0000,0000,0100,0000,0000)) == 0 ? 0 : 1;
  outMemoryTypeIsSupportedArrayOf32[11] = (resourceMemoryTypesSupported & REDGPU_B32(0000,0000,0000,0000,0000,1000,0000,0000)) == 0 ? 0 : 1;
  outMemoryTypeIsSupportedArrayOf32[12] = (resourceMemoryTypesSupported & REDGPU_B32(0000,0000,0000,0000,0001,0000,0000,0000)) == 0 ? 0 : 1;
  outMemoryTypeIsSupportedArrayOf32[13] = (resourceMemoryTypesSupported & REDGPU_B32(0000,0000,0000,0000,0010,0000,0000,0000)) == 0 ? 0 : 1;
  outMemoryTypeIsSupportedArrayOf32[14] = (resourceMemoryTypesSupported & REDGPU_B32(0000,0000,0000,0000,0100,0000,0000,0000)) == 0 ? 0 : 1;
  outMemoryTypeIsSupportedArrayOf32[15] = (resourceMemoryTypesSupported & REDGPU_B32(0000,0000,0000,0000,1000,0000,0000,0000)) == 0 ? 0 : 1;
  outMemoryTypeIsSupportedArrayOf32[16] = (resourceMemoryTypesSupported & REDGPU_B32(0000,0000,0000,0001,0000,0000,0000,0000)) == 0 ? 0 : 1;
  outMemoryTypeIsSupportedArrayOf32[17] = (resourceMemoryTypesSupported & REDGPU_B32(0000,0000,0000,0010,0000,0000,0000,0000)) == 0 ? 0 : 1;
  outMemoryTypeIsSupportedArrayOf32[18] = (resourceMemoryTypesSupported & REDGPU_B32(0000,0000,0000,0100,0000,0000,0000,0000)) == 0 ? 0 : 1;
  outMemoryTypeIsSupportedArrayOf32[19] = (resourceMemoryTypesSupported & REDGPU_B32(0000,0000,0000,1000,0000,0000,0000,0000)) == 0 ? 0 : 1;
  outMemoryTypeIsSupportedArrayOf32[20] = (resourceMemoryTypesSupported & REDGPU_B32(0000,0000,0001,0000,0000,0000,0000,0000)) == 0 ? 0 : 1;
  outMemoryTypeIsSupportedArrayOf32[21] = (resourceMemoryTypesSupported & REDGPU_B32(0000,0000,0010,0000,0000,0000,0000,0000)) == 0 ? 0 : 1;
  outMemoryTypeIsSupportedArrayOf32[22] = (resourceMemoryTypesSupported & REDGPU_B32(0000,0000,0100,0000,0000,0000,0000,0000)) == 0 ? 0 : 1;
  outMemoryTypeIsSupportedArrayOf32[23] = (resourceMemoryTypesSupported & REDGPU_B32(0000,0000,1000,0000,0000,0000,0000,0000)) == 0 ? 0 : 1;
  outMemoryTypeIsSupportedArrayOf32[24] = (resourceMemoryTypesSupported & REDGPU_B32(0000,0001,0000,0000,0000,0000,0000,0000)) == 0 ? 0 : 1;
  outMemoryTypeIsSupportedArrayOf32[25] = (resourceMemoryTypesSupported & REDGPU_B32(0000,0010,0000,0000,0000,0000,0000,0000)) == 0 ? 0 : 1;
  outMemoryTypeIsSupportedArrayOf32[26] = (resourceMemoryTypesSupported & REDGPU_B32(0000,0100,0000,0000,0000,0000,0000,0000)) == 0 ? 0 : 1;
  outMemoryTypeIsSupportedArrayOf32[27] = (resourceMemoryTypesSupported & REDGPU_B32(0000,1000,0000,0000,0000,0000,0000,0000)) == 0 ? 0 : 1;
  outMemoryTypeIsSupportedArrayOf32[28] = (resourceMemoryTypesSupported & REDGPU_B32(0001,0000,0000,0000,0000,0000,0000,0000)) == 0 ? 0 : 1;
  outMemoryTypeIsSupportedArrayOf32[29] = (resourceMemoryTypesSupported & REDGPU_B32(0010,0000,0000,0000,0000,0000,0000,0000)) == 0 ? 0 : 1;
  outMemoryTypeIsSupportedArrayOf32[30] = (resourceMemoryTypesSupported & REDGPU_B32(0100,0000,0000,0000,0000,0000,0000,0000)) == 0 ? 0 : 1;
  outMemoryTypeIsSupportedArrayOf32[31] = (resourceMemoryTypesSupported & REDGPU_B32(1000,0000,0000,0000,0000,0000,0000,0000)) == 0 ? 0 : 1;
}

static unsigned vfeEmuReBARInternalMemoryTypeIndexPickFirstUploadIncludingNonCoherent(const RedGpuInfo * gpuInfo, unsigned memoryTypesSupported) {
  {
    unsigned index = red2MemoryTypeIndexPickFirstUpload(gpuInfo, memoryTypesSupported);
    if (index != (unsigned)-1) {
      return index;
    }
  }

  unsigned char arrayMemoryTypeIsSupported[32] = {0};
  vfeEmuReBARInternalFillMemoryTypeIsSupportedArray(memoryTypesSupported, arrayMemoryTypeIsSupported);

  for (int isGpuVram = 0; isGpuVram < 2; isGpuVram += 1) { // NOTE(Constantine): First, we look for non-VRAM heaps, then can fall back to VRAM heaps.
    for (unsigned i = 0; i < gpuInfo->memoryTypesCount; i += 1) {
      const RedMemoryType * type = &gpuInfo->memoryTypes[i];
      if (arrayMemoryTypeIsSupported[i] == 1 &&
          type->isCpuMappable == 1 &&
        //type->isCpuCoherent == 1 &&
          type->isCpuCached   == 0 &&
          gpuInfo->memoryHeaps[type->memoryHeapIndex].isGpuVram == isGpuVram &&
          gpuInfo->memoryHeaps[type->memoryHeapIndex].memoryBytesCount > 0)
      {
        return i;
      }
    }
    for (unsigned i = 0; i < gpuInfo->memoryTypesCount; i += 1) {
      const RedMemoryType * type = &gpuInfo->memoryTypes[i];
      if (arrayMemoryTypeIsSupported[i] == 1 &&
          type->isCpuMappable == 1 &&
        //type->isCpuCoherent == 1 &&
          gpuInfo->memoryHeaps[type->memoryHeapIndex].isGpuVram == isGpuVram &&
          gpuInfo->memoryHeaps[type->memoryHeapIndex].memoryBytesCount > 0)
      {
        return i;
      }
    }
  }

  return -1;
}

static unsigned vfeEmuReBARInternalMemoryTypeIndexPickFirstReadbackIncludingNonCoherent(const RedGpuInfo * gpuInfo, unsigned memoryTypesSupported) {
  {
    unsigned index = red2MemoryTypeIndexPickFirstReadback(gpuInfo, memoryTypesSupported);
    if (index != (unsigned)-1) {
      return index;
    }
  }

  unsigned char arrayMemoryTypeIsSupported[32] = {0};
  vfeEmuReBARInternalFillMemoryTypeIsSupportedArray(memoryTypesSupported, arrayMemoryTypeIsSupported);

  for (int isGpuVram = 0; isGpuVram < 2; isGpuVram += 1) { // NOTE(Constantine): First, we look for non-VRAM heaps, then can fall back to VRAM heaps.
    for (unsigned i = 0; i < gpuInfo->memoryTypesCount; i += 1) {
      const RedMemoryType * type = &gpuInfo->memoryTypes[i];
      if (arrayMemoryTypeIsSupported[i] == 1 &&
          type->isCpuMappable == 1 &&
        //type->isCpuCoherent == 1 &&
          type->isCpuCached   == 1 &&
          gpuInfo->memoryHeaps[type->memoryHeapIndex].isGpuVram == isGpuVram &&
          gpuInfo->memoryHeaps[type->memoryHeapIndex].memoryBytesCount > 0)
      {
        return i;
      }
    }
    for (unsigned i = 0; i < gpuInfo->memoryTypesCount; i += 1) {
      const RedMemoryType * type = &gpuInfo->memoryTypes[i];
      if (arrayMemoryTypeIsSupported[i] == 1 &&
          type->isCpuMappable == 1 &&
        //type->isCpuCoherent == 1 &&
          gpuInfo->memoryHeaps[type->memoryHeapIndex].isGpuVram == isGpuVram &&
          gpuInfo->memoryHeaps[type->memoryHeapIndex].memoryBytesCount > 0)
      {
        return i;
      }
    }
  }

  return -1;
}

VFE_REBAR_API_PRE void * VFE_REBAR_API_POST vfeReBARMallocSharedFL(gpu_handle_context_t context, uint64_t bytesCount, VfeReBARMallocShared * outHandles, const char * optionalFile, int optionalLine) {
  vf_handle_context_t * vkfast = (vf_handle_context_t *)(void *)context;

  RedHandleGpu gpu = vkfast->gpu;

  REDGPU_2_EXPECTWG(!"vfeReBARMallocShared() expects input bytesCount > 0" || bytesCount > 0);

  RedArray arrayVram = {0};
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
      outArray, &arrayVram,
      outStatuses, NULL,
      optionalFile, optionalFile,
      optionalLine, optionalLine,
      optionalUserData, NULL
    );
    REDGPU_2_EXPECTWG(arrayVram.handle != NULL);
    REDGPU_2_EXPECTWG((arrayVram.memoryBytesCount - bytesCount) == 0);
  }

  RedArray arrayUpload = {0};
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
      outArray, &arrayUpload,
      outStatuses, NULL,
      optionalFile, optionalFile,
      optionalLine, optionalLine,
      optionalUserData, NULL
    );
    REDGPU_2_EXPECTWG(arrayUpload.handle != NULL);
    REDGPU_2_EXPECTWG((arrayUpload.memoryBytesCount - bytesCount) == 0);
  }

  unsigned memoryTypeIndexVram = red2MemoryTypeIndexPickFirstVram(vkfast->gpuInfo, arrayVram.memoryTypesSupported);
  REDGPU_2_EXPECTWG(!"Memory type index pick fail" || (memoryTypeIndexVram != -1));

  unsigned memoryTypeIndexUpload = vfeEmuReBARInternalMemoryTypeIndexPickFirstUploadIncludingNonCoherent(vkfast->gpuInfo, arrayUpload.memoryTypesSupported);
  REDGPU_2_EXPECTWG(!"Memory type index pick fail" || (memoryTypeIndexUpload != -1));

  RedHandleMemory memoryVram = NULL;
  np(redMemoryAllocate,
    context, vkfast->context,
    gpu, vkfast->gpu,
    handleName, NULL,
    bytesCount, arrayVram.memoryBytesCount,
    memoryTypeIndex, memoryTypeIndexVram,
    dedicateToArray, NULL,
    dedicateToImage, NULL,
    memoryBitflags, 0,
    outMemory, &memoryVram,
    outStatuses, NULL,
    optionalFile, optionalFile,
    optionalLine, optionalLine,
    optionalUserData, NULL
  );
  REDGPU_2_EXPECTWG(memoryVram != NULL);

  RedHandleMemory memoryUpload = NULL;
  np(redMemoryAllocate,
    context, vkfast->context,
    gpu, vkfast->gpu,
    handleName, NULL,
    bytesCount, arrayUpload.memoryBytesCount,
    memoryTypeIndex, memoryTypeIndexUpload,
    dedicateToArray, NULL,
    dedicateToImage, NULL,
    memoryBitflags, 0,
    outMemory, &memoryUpload,
    outStatuses, NULL,
    optionalFile, optionalFile,
    optionalLine, optionalLine,
    optionalUserData, NULL
  );
  REDGPU_2_EXPECTWG(memoryUpload != NULL);

  {
    RedMemoryArray memoryArray = {0};
    memoryArray.setTo1000157000  = 1000157000;
    memoryArray.setTo0           = 0;
    memoryArray.array            = arrayVram.handle;
    memoryArray.memory           = memoryVram;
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
  }

  {
    RedMemoryArray memoryArray = {0};
    memoryArray.setTo1000157000  = 1000157000;
    memoryArray.setTo0           = 0;
    memoryArray.array            = arrayUpload.handle;
    memoryArray.memory           = memoryUpload;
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
  }

  void * volatilePointerUpload = NULL;
  np(redMemoryMap,
    context, vkfast->context,
    gpu, vkfast->gpu,
    mappableMemory, memoryUpload,
    mappableMemoryBytesFirst, 0,
    mappableMemoryBytesCount, bytesCount,
    outVolatilePointer, &volatilePointerUpload,
    outStatuses, NULL,
    optionalFile, optionalFile,
    optionalLine, optionalLine,
    optionalUserData, NULL
  );
  REDGPU_2_EXPECTWG(volatilePointerUpload != NULL);

  REDGPU_2_EXPECTWG(outHandles != NULL);
  // Filling
  // VfeReBARMallocShared;
  outHandles->base           = (unsigned char *)volatilePointerUpload;
  outHandles->array          = arrayVram;
  outHandles->memory         = memoryVram;
  outHandles->bytesCount     = bytesCount;
  vfeReBARGetStorageRawFL(context, outHandles, NULL, -1, &outHandles->storageRaw, optionalFile, optionalLine);

  outHandles->uploadPtr      = (unsigned char *)volatilePointerUpload;
  outHandles->readbackPtr    = NULL;
  outHandles->needsToCopyFromBasePtr = 0;
  outHandles->arrayUpload    = arrayUpload;
  outHandles->memoryUpload   = memoryUpload;
  outHandles->arrayReadback  = (RedArray){0};
  outHandles->memoryReadback = NULL;

  return volatilePointerUpload;
}

VFE_REBAR_API_PRE void * VFE_REBAR_API_POST vfeReBARMallocShared(gpu_handle_context_t context, uint64_t bytesCount, VfeReBARMallocShared * outHandles) {
  return vfeReBARMallocSharedFL(context, bytesCount, outHandles, NULL, 0);
}

VFE_REBAR_API_PRE void VFE_REBAR_API_POST vfeReBARFreeShared(gpu_handle_context_t context, VfeReBARMallocShared * handles) {
  const char * optionalFile = NULL;
  int optionalLine = 0;

  vf_handle_context_t * vkfast = (vf_handle_context_t *)(void *)context;

  if (handles->needsToCopyFromBasePtr == 1) {
    red32MemoryFree(handles->base);
  }

  if (handles->memoryUpload != NULL) {
    np(redMemoryUnmap,
      context, vkfast->context,
      gpu, vkfast->gpu,
      mappableMemory, handles->memoryUpload,
      optionalFile, optionalFile,
      optionalLine, optionalLine,
      optionalUserData, NULL
    );
  }

  if (handles->memoryReadback != NULL) {
    np(redMemoryUnmap,
      context, vkfast->context,
      gpu, vkfast->gpu,
      mappableMemory, handles->memoryReadback,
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
    handleType, RED_HANDLE_TYPE_ARRAY,
    handle, handles->arrayUpload.handle,
    optionalHandle2, NULL,
    optionalFile, optionalFile,
    optionalLine, optionalLine,
    optionalUserData, NULL
  );

  np(red2DestroyHandle,
    context, vkfast->context,
    gpu, vkfast->gpu,
    handleType, RED_HANDLE_TYPE_ARRAY,
    handle, handles->arrayReadback.handle,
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

  np(red2DestroyHandle,
    context, vkfast->context,
    gpu, vkfast->gpu,
    handleType, RED_HANDLE_TYPE_MEMORY,
    handle, handles->memoryUpload,
    optionalHandle2, NULL,
    optionalFile, optionalFile,
    optionalLine, optionalLine,
    optionalUserData, NULL
  );

  np(red2DestroyHandle,
    context, vkfast->context,
    gpu, vkfast->gpu,
    handleType, RED_HANDLE_TYPE_MEMORY,
    handle, handles->memoryReadback,
    optionalHandle2, NULL,
    optionalFile, optionalFile,
    optionalLine, optionalLine,
    optionalUserData, NULL
  );
}

// NOTE(Constantine)(Dec 5, 2026): Emulation-related ReBAR procedures for dGPUs that don't support ReBAR feature:

VFE_REBAR_API_PRE void * VFE_REBAR_API_POST vfeEmuReBARMallocSharedReadbackOnlyFL(gpu_handle_context_t context, uint64_t bytesCount, VfeReBARMallocShared * outHandles, const char * optionalFile, int optionalLine) {
  vf_handle_context_t * vkfast = (vf_handle_context_t *)(void *)context;

  RedHandleGpu gpu = vkfast->gpu;

  REDGPU_2_EXPECTWG(!"vfeReBARMallocShared() expects input bytesCount > 0" || bytesCount > 0);

  RedArray arrayVram = {0};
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
      outArray, &arrayVram,
      outStatuses, NULL,
      optionalFile, optionalFile,
      optionalLine, optionalLine,
      optionalUserData, NULL
    );
    REDGPU_2_EXPECTWG(arrayVram.handle != NULL);
    REDGPU_2_EXPECTWG((arrayVram.memoryBytesCount - bytesCount) == 0);
  }

  RedArray arrayReadback = {0};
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
      outArray, &arrayReadback,
      outStatuses, NULL,
      optionalFile, optionalFile,
      optionalLine, optionalLine,
      optionalUserData, NULL
    );
    REDGPU_2_EXPECTWG(arrayReadback.handle != NULL);
    REDGPU_2_EXPECTWG((arrayReadback.memoryBytesCount - bytesCount) == 0);
  }

  unsigned memoryTypeIndexVram = red2MemoryTypeIndexPickFirstVram(vkfast->gpuInfo, arrayVram.memoryTypesSupported);
  REDGPU_2_EXPECTWG(!"Memory type index pick fail" || (memoryTypeIndexVram != -1));

  unsigned memoryTypeIndexReadback = vfeEmuReBARInternalMemoryTypeIndexPickFirstReadbackIncludingNonCoherent(vkfast->gpuInfo, arrayReadback.memoryTypesSupported);
  REDGPU_2_EXPECTWG(!"Memory type index pick fail" || (memoryTypeIndexReadback != -1));

  RedHandleMemory memoryVram = NULL;
  np(redMemoryAllocate,
    context, vkfast->context,
    gpu, vkfast->gpu,
    handleName, NULL,
    bytesCount, arrayVram.memoryBytesCount,
    memoryTypeIndex, memoryTypeIndexVram,
    dedicateToArray, NULL,
    dedicateToImage, NULL,
    memoryBitflags, 0,
    outMemory, &memoryVram,
    outStatuses, NULL,
    optionalFile, optionalFile,
    optionalLine, optionalLine,
    optionalUserData, NULL
  );
  REDGPU_2_EXPECTWG(memoryVram != NULL);

  RedHandleMemory memoryReadback = NULL;
  np(redMemoryAllocate,
    context, vkfast->context,
    gpu, vkfast->gpu,
    handleName, NULL,
    bytesCount, arrayReadback.memoryBytesCount,
    memoryTypeIndex, memoryTypeIndexReadback,
    dedicateToArray, NULL,
    dedicateToImage, NULL,
    memoryBitflags, 0,
    outMemory, &memoryReadback,
    outStatuses, NULL,
    optionalFile, optionalFile,
    optionalLine, optionalLine,
    optionalUserData, NULL
  );
  REDGPU_2_EXPECTWG(memoryReadback != NULL);

  {
    RedMemoryArray memoryArray = {0};
    memoryArray.setTo1000157000  = 1000157000;
    memoryArray.setTo0           = 0;
    memoryArray.array            = arrayVram.handle;
    memoryArray.memory           = memoryVram;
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
  }

  {
    RedMemoryArray memoryArray = {0};
    memoryArray.setTo1000157000  = 1000157000;
    memoryArray.setTo0           = 0;
    memoryArray.array            = arrayReadback.handle;
    memoryArray.memory           = memoryReadback;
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
  }

  void * volatilePointerReadback = NULL;
  np(redMemoryMap,
    context, vkfast->context,
    gpu, vkfast->gpu,
    mappableMemory, memoryReadback,
    mappableMemoryBytesFirst, 0,
    mappableMemoryBytesCount, bytesCount,
    outVolatilePointer, &volatilePointerReadback,
    outStatuses, NULL,
    optionalFile, optionalFile,
    optionalLine, optionalLine,
    optionalUserData, NULL
  );
  REDGPU_2_EXPECTWG(volatilePointerReadback != NULL);

  REDGPU_2_EXPECTWG(outHandles != NULL);
  // Filling
  // VfeReBARMallocShared;
  outHandles->base           = (unsigned char *)volatilePointerReadback;
  outHandles->array          = arrayVram;
  outHandles->memory         = memoryVram;
  outHandles->bytesCount     = bytesCount;
  vfeReBARGetStorageRawFL(context, outHandles, NULL, -1, &outHandles->storageRaw, optionalFile, optionalLine);

  outHandles->uploadPtr      = NULL;
  outHandles->readbackPtr    = (unsigned char *)volatilePointerReadback;
  outHandles->needsToCopyFromBasePtr = 0;
  outHandles->arrayUpload    = (RedArray){0};
  outHandles->memoryUpload   = NULL;
  outHandles->arrayReadback  = arrayReadback;
  outHandles->memoryReadback = memoryReadback;

  return volatilePointerReadback;
}

VFE_REBAR_API_PRE void * VFE_REBAR_API_POST vfeEmuReBARMallocSharedReadbackOnly(gpu_handle_context_t context, uint64_t bytesCount, VfeReBARMallocShared * outHandles) {
  return vfeEmuReBARMallocSharedReadbackOnlyFL(context, bytesCount, outHandles, NULL, 0);
}

VFE_REBAR_API_PRE void * VFE_REBAR_API_POST vfeEmuReBARMallocSharedWithReadbackFL(gpu_handle_context_t context, uint64_t bytesCount, VfeReBARMallocShared * outHandles, const char * optionalFile, int optionalLine) {
  vf_handle_context_t * vkfast = (vf_handle_context_t *)(void *)context;

  RedHandleGpu gpu = vkfast->gpu;

  REDGPU_2_EXPECTWG(!"vfeReBARMallocShared() expects input bytesCount > 0" || bytesCount > 0);

  RedArray arrayVram = {0};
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
      outArray, &arrayVram,
      outStatuses, NULL,
      optionalFile, optionalFile,
      optionalLine, optionalLine,
      optionalUserData, NULL
    );
    REDGPU_2_EXPECTWG(arrayVram.handle != NULL);
    REDGPU_2_EXPECTWG((arrayVram.memoryBytesCount - bytesCount) == 0);
  }

  RedArray arrayUpload = {0};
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
      outArray, &arrayUpload,
      outStatuses, NULL,
      optionalFile, optionalFile,
      optionalLine, optionalLine,
      optionalUserData, NULL
    );
    REDGPU_2_EXPECTWG(arrayUpload.handle != NULL);
    REDGPU_2_EXPECTWG((arrayUpload.memoryBytesCount - bytesCount) == 0);
  }

  RedArray arrayReadback = {0};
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
      outArray, &arrayReadback,
      outStatuses, NULL,
      optionalFile, optionalFile,
      optionalLine, optionalLine,
      optionalUserData, NULL
    );
    REDGPU_2_EXPECTWG(arrayReadback.handle != NULL);
    REDGPU_2_EXPECTWG((arrayReadback.memoryBytesCount - bytesCount) == 0);
  }

  unsigned memoryTypeIndexVram = red2MemoryTypeIndexPickFirstVram(vkfast->gpuInfo, arrayVram.memoryTypesSupported);
  REDGPU_2_EXPECTWG(!"Memory type index pick fail" || (memoryTypeIndexVram != -1));

  unsigned memoryTypeIndexUpload = vfeEmuReBARInternalMemoryTypeIndexPickFirstUploadIncludingNonCoherent(vkfast->gpuInfo, arrayUpload.memoryTypesSupported);
  REDGPU_2_EXPECTWG(!"Memory type index pick fail" || (memoryTypeIndexUpload != -1));

  unsigned memoryTypeIndexReadback = vfeEmuReBARInternalMemoryTypeIndexPickFirstReadbackIncludingNonCoherent(vkfast->gpuInfo, arrayReadback.memoryTypesSupported);
  REDGPU_2_EXPECTWG(!"Memory type index pick fail" || (memoryTypeIndexReadback != -1));

  RedHandleMemory memoryVram = NULL;
  np(redMemoryAllocate,
    context, vkfast->context,
    gpu, vkfast->gpu,
    handleName, NULL,
    bytesCount, arrayVram.memoryBytesCount,
    memoryTypeIndex, memoryTypeIndexVram,
    dedicateToArray, NULL,
    dedicateToImage, NULL,
    memoryBitflags, 0,
    outMemory, &memoryVram,
    outStatuses, NULL,
    optionalFile, optionalFile,
    optionalLine, optionalLine,
    optionalUserData, NULL
  );
  REDGPU_2_EXPECTWG(memoryVram != NULL);

  RedHandleMemory memoryUpload = NULL;
  np(redMemoryAllocate,
    context, vkfast->context,
    gpu, vkfast->gpu,
    handleName, NULL,
    bytesCount, arrayUpload.memoryBytesCount,
    memoryTypeIndex, memoryTypeIndexUpload,
    dedicateToArray, NULL,
    dedicateToImage, NULL,
    memoryBitflags, 0,
    outMemory, &memoryUpload,
    outStatuses, NULL,
    optionalFile, optionalFile,
    optionalLine, optionalLine,
    optionalUserData, NULL
  );
  REDGPU_2_EXPECTWG(memoryUpload != NULL);

  RedHandleMemory memoryReadback = NULL;
  np(redMemoryAllocate,
    context, vkfast->context,
    gpu, vkfast->gpu,
    handleName, NULL,
    bytesCount, arrayReadback.memoryBytesCount,
    memoryTypeIndex, memoryTypeIndexReadback,
    dedicateToArray, NULL,
    dedicateToImage, NULL,
    memoryBitflags, 0,
    outMemory, &memoryReadback,
    outStatuses, NULL,
    optionalFile, optionalFile,
    optionalLine, optionalLine,
    optionalUserData, NULL
  );
  REDGPU_2_EXPECTWG(memoryReadback != NULL);

  {
    RedMemoryArray memoryArray = {0};
    memoryArray.setTo1000157000  = 1000157000;
    memoryArray.setTo0           = 0;
    memoryArray.array            = arrayVram.handle;
    memoryArray.memory           = memoryVram;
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
  }

  {
    RedMemoryArray memoryArray = {0};
    memoryArray.setTo1000157000  = 1000157000;
    memoryArray.setTo0           = 0;
    memoryArray.array            = arrayUpload.handle;
    memoryArray.memory           = memoryUpload;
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
  }

  {
    RedMemoryArray memoryArray = {0};
    memoryArray.setTo1000157000  = 1000157000;
    memoryArray.setTo0           = 0;
    memoryArray.array            = arrayReadback.handle;
    memoryArray.memory           = memoryReadback;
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
  }

  void * volatilePointerUpload = NULL;
  np(redMemoryMap,
    context, vkfast->context,
    gpu, vkfast->gpu,
    mappableMemory, memoryUpload,
    mappableMemoryBytesFirst, 0,
    mappableMemoryBytesCount, bytesCount,
    outVolatilePointer, &volatilePointerUpload,
    outStatuses, NULL,
    optionalFile, optionalFile,
    optionalLine, optionalLine,
    optionalUserData, NULL
  );
  REDGPU_2_EXPECTWG(volatilePointerUpload != NULL);

  void * volatilePointerReadback = NULL;
  np(redMemoryMap,
    context, vkfast->context,
    gpu, vkfast->gpu,
    mappableMemory, memoryReadback,
    mappableMemoryBytesFirst, 0,
    mappableMemoryBytesCount, bytesCount,
    outVolatilePointer, &volatilePointerReadback,
    outStatuses, NULL,
    optionalFile, optionalFile,
    optionalLine, optionalLine,
    optionalUserData, NULL
  );
  REDGPU_2_EXPECTWG(volatilePointerReadback != NULL);

  void * volatilePointerMalloc = red32MemoryCalloc(bytesCount); // NOTE(Constantine): Memory alignment?
  REDGPU_2_EXPECTWG(volatilePointerMalloc != NULL);

  REDGPU_2_EXPECTWG(outHandles != NULL);
  // Filling
  // VfeReBARMallocShared;
  outHandles->base           = (unsigned char *)volatilePointerMalloc;
  outHandles->array          = arrayVram;
  outHandles->memory         = memoryVram;
  outHandles->bytesCount     = bytesCount;
  vfeReBARGetStorageRawFL(context, outHandles, NULL, -1, &outHandles->storageRaw, optionalFile, optionalLine);

  outHandles->uploadPtr      = (unsigned char *)volatilePointerUpload;
  outHandles->readbackPtr    = (unsigned char *)volatilePointerReadback;
  outHandles->needsToCopyFromBasePtr = 1;
  outHandles->arrayUpload    = arrayUpload;
  outHandles->memoryUpload   = memoryUpload;
  outHandles->arrayReadback  = arrayReadback;
  outHandles->memoryReadback = memoryReadback;

  return volatilePointerMalloc;
}

VFE_REBAR_API_PRE void * VFE_REBAR_API_POST vfeEmuReBARMallocSharedWithReadback(gpu_handle_context_t context, uint64_t bytesCount, VfeReBARMallocShared * outHandles) {
  return vfeEmuReBARMallocSharedWithReadbackFL(context, bytesCount, outHandles, NULL, 0);
}

VFE_REBAR_API_PRE void VFE_REBAR_API_POST vfeEmuReBARUploadFL(gpu_handle_context_t context, VfeReBARMallocShared * handles, unsigned char * pointerStart, uint64_t bytesCount, const char * optionalFile, int optionalLine) {
  vf_handle_context_t * vkfast = (vf_handle_context_t *)(void *)context;

  RedHandleGpu gpu = vkfast->gpu;

  uint64_t bytesFirst = 0;
  {
    if (pointerStart == NULL) {
      pointerStart = handles->base;
    }

    REDGPU_2_EXPECTWG(pointerStart >= handles->base);

    if (bytesCount == 0) {
      return;
    }

    bytesFirst = pointerStart - handles->base;
    if (bytesCount == (uint64_t)-1) {
      bytesCount = handles->bytesCount - bytesFirst;
    }

    REDGPU_2_EXPECTWG((bytesFirst + bytesCount) <= handles->bytesCount);
  }

  if (handles->needsToCopyFromBasePtr == 1) {
    red32MemoryCopy(&handles->uploadPtr[bytesFirst], &handles->base[bytesFirst], bytesCount);
  }

  {
    RedMappableMemoryRange flushRange = {0};
    flushRange.setTo6 = 6;
    flushRange.setTo0 = 0;
    flushRange.mappableMemory = handles->memoryUpload;
    flushRange.mappableMemoryRangeBytesFirst = bytesFirst;
    flushRange.mappableMemoryRangeBytesCount = bytesCount;

    RedStatuses opstatuses = {(RedStatus)0};
    np(redMemoryNonCoherentFlush,
      context, vkfast->context,
      gpu, vkfast->gpu,
      mappableMemoryRangesCount, 1,
      mappableMemoryRanges, &flushRange,
      outStatuses, &opstatuses,
      optionalFile, optionalFile,
      optionalLine, optionalLine,
      optionalUserData, NULL
    );
    REDGPU_2_EXPECTWG(opstatuses.statusError == RED_STATUS_SUCCESS);
  }

  uint64_t batchId = vfeEmuReBARUploadBatchFL(context, handles, pointerStart, bytesCount, optionalFile, optionalLine);

  if (batchId == 0) {
    return;
  }

  RedHandleCalls batchRaw = vfBatchGetRawHandle(context, batchId, optionalFile, optionalLine);
  // TODO(Constantine)(Dec 5, 2026): Use vfAsyncBatchExecuteRawEx() instead, to execute work on specific queues.
  uint64_t wait = np(vfAsyncBatchExecuteRaw,
    context, context,
    batch_raw_count, 1,
    batch_raw, &batchRaw,
    gpu_threads_count, 0,
    gpu_threads, NULL,
    gpu_threads_array_of_65536_int_values, NULL,
    optional_file, optionalFile,
    optional_line, optionalLine
  );
  vfAsyncWaitToFinish(context, wait, optionalFile, optionalLine);
  vfIdDestroy(1, &batchId, optionalFile, optionalLine);
}

VFE_REBAR_API_PRE void VFE_REBAR_API_POST vfeEmuReBARUpload(gpu_handle_context_t context, VfeReBARMallocShared * handles, unsigned char * pointerStart, uint64_t bytesCount) {
  vfeEmuReBARUploadFL(context, handles, pointerStart, bytesCount, NULL, 0);
}

VFE_REBAR_API_PRE void VFE_REBAR_API_POST vfeEmuReBARReadbackFL(gpu_handle_context_t context, VfeReBARMallocShared * handles, unsigned char * pointerStart, uint64_t bytesCount, const char * optionalFile, int optionalLine) {
  vf_handle_context_t * vkfast = (vf_handle_context_t *)(void *)context;

  RedHandleGpu gpu = vkfast->gpu;

  uint64_t bytesFirst = 0;
  {
    if (pointerStart == NULL) {
      pointerStart = handles->base;
    }

    REDGPU_2_EXPECTWG(pointerStart >= handles->base);

    if (bytesCount == 0) {
      return;
    }

    bytesFirst = pointerStart - handles->base;
    if (bytesCount == (uint64_t)-1) {
      bytesCount = handles->bytesCount - bytesFirst;
    }

    REDGPU_2_EXPECTWG((bytesFirst + bytesCount) <= handles->bytesCount);
  }

  uint64_t batchId = vfeEmuReBARReadbackBatchFL(context, handles, pointerStart, bytesCount, optionalFile, optionalLine);

  if (batchId == 0) {
    return;
  }

  RedHandleCalls batchRaw = vfBatchGetRawHandle(context, batchId, optionalFile, optionalLine);
  // TODO(Constantine)(Dec 5, 2026): Use vfAsyncBatchExecuteRawEx() instead, to execute work on specific queues.
  uint64_t wait = np(vfAsyncBatchExecuteRaw,
    context, context,
    batch_raw_count, 1,
    batch_raw, &batchRaw,
    gpu_threads_count, 0,
    gpu_threads, NULL,
    gpu_threads_array_of_65536_int_values, NULL,
    optional_file, optionalFile,
    optional_line, optionalLine
  );
  vfAsyncWaitToFinish(context, wait, optionalFile, optionalLine);
  vfIdDestroy(1, &batchId, optionalFile, optionalLine);

  {
    RedMappableMemoryRange invalidateRange = {0};
    invalidateRange.setTo6 = 6;
    invalidateRange.setTo0 = 0;
    invalidateRange.mappableMemory = handles->memoryReadback;
    invalidateRange.mappableMemoryRangeBytesFirst = bytesFirst;
    invalidateRange.mappableMemoryRangeBytesCount = bytesCount;

    RedStatuses opstatuses = {(RedStatus)0};
    np(redMemoryNonCoherentInvalidate,
      context, vkfast->context,
      gpu, vkfast->gpu,
      mappableMemoryRangesCount, 1,
      mappableMemoryRanges, &invalidateRange,
      outStatuses, &opstatuses,
      optionalFile, optionalFile,
      optionalLine, optionalLine,
      optionalUserData, NULL
    );
    REDGPU_2_EXPECTWG(opstatuses.statusError == RED_STATUS_SUCCESS);
  }

  if (handles->needsToCopyFromBasePtr == 1) {
    red32MemoryCopy(&handles->base[bytesFirst], &handles->readbackPtr[bytesFirst], bytesCount);
  }
}

VFE_REBAR_API_PRE void VFE_REBAR_API_POST vfeEmuReBARReadback(gpu_handle_context_t context, VfeReBARMallocShared * handles, unsigned char * pointerStart, uint64_t bytesCount) {
  vfeEmuReBARReadbackFL(context, handles, pointerStart, bytesCount, NULL, 0);
}

VFE_REBAR_API_PRE uint64_t VFE_REBAR_API_POST vfeEmuReBARUploadBatchFL(gpu_handle_context_t context, VfeReBARMallocShared * handles, unsigned char * pointerStart, uint64_t bytesCount, const char * optionalFile, int optionalLine) {
  // NOTE(Constantine)(Dec 5, 2026):
  // Note vfeEmuReBARUploadBatch() doesn't copy and flush memory from base pointer to uploadPtr,
  // so the user needs to either use vfeEmuReBARUpload() or copy and flush memory himself/herself.
  // In future, I can add an arrayed version of vfeEmuReBARUpload() procedure that generates and submits many batches in one go.

  vf_handle_context_t * vkfast = (vf_handle_context_t *)(void *)context;

  RedHandleGpu gpu = vkfast->gpu;

  REDGPU_2_EXPECTWG(handles->uploadPtr != NULL);

  uint64_t bytesFirst = 0;
  {
    if (pointerStart == NULL) {
      pointerStart = handles->base;
    }

    REDGPU_2_EXPECTWG(pointerStart >= handles->base);

    if (bytesCount == 0) {
      return 0;
    }

    bytesFirst = pointerStart - handles->base;
    if (bytesCount == (uint64_t)-1) {
      bytesCount = handles->bytesCount - bytesFirst;
    }

    REDGPU_2_EXPECTWG((bytesFirst + bytesCount) <= handles->bytesCount);
  }

  // TODO(Constantine)(Dec 5, 2026): Use vfBatchBeginEx() instead, to execute work on specific queues.
  uint64_t batchId = np(vfBatchBegin,
    context, context,
    existing_batch_id, 0,
    batch_info, NULL,
    optional_debug_name, NULL,
    optional_file, optionalFile,
    optional_line, optionalLine
  );
  RedCopyArrayRange copyRange = {0};
  copyRange.arrayRBytesFirst = bytesFirst;
  copyRange.arrayWBytesFirst = bytesFirst;
  copyRange.bytesCount       = bytesCount;
  np(vfBatchStorageCopyRaw,
    context, context,
    batch_id, batchId,
    from_storage_raw, handles->arrayUpload.handle,
    to_storage_raw, handles->array.handle,
    range, &copyRange,
    optional_file, optionalFile,
    optional_line, optionalLine
  );
  vfBatchEnd(context, batchId, optionalFile, optionalLine);

  return batchId;
}

VFE_REBAR_API_PRE uint64_t VFE_REBAR_API_POST vfeEmuReBARUploadBatch(gpu_handle_context_t context, VfeReBARMallocShared * handles, unsigned char * pointerStart, uint64_t bytesCount) {
  return vfeEmuReBARUploadBatchFL(context, handles, pointerStart, bytesCount, NULL, 0);
}

VFE_REBAR_API_PRE uint64_t VFE_REBAR_API_POST vfeEmuReBARReadbackBatchFL(gpu_handle_context_t context, VfeReBARMallocShared * handles, unsigned char * pointerStart, uint64_t bytesCount, const char * optionalFile, int optionalLine) {
  // NOTE(Constantine)(Dec 5, 2026):
  // Note vfeEmuReBARReadbackBatch() doesn't invalidate and copy memory from readbackPtr to base pointer,
  // so the user needs to either use vfeEmuReBARReadback() or invalidate and copy memory himself/herself.
  // In future, I can add an arrayed version of vfeEmuReBARReadback() procedure that generates and submits many batches in one go.

  vf_handle_context_t * vkfast = (vf_handle_context_t *)(void *)context;

  RedHandleGpu gpu = vkfast->gpu;

  REDGPU_2_EXPECTWG(handles->readbackPtr != NULL);

  uint64_t bytesFirst = 0;
  {
    if (pointerStart == NULL) {
      pointerStart = handles->base;
    }

    REDGPU_2_EXPECTWG(pointerStart >= handles->base);

    if (bytesCount == 0) {
      return 0;
    }

    bytesFirst = pointerStart - handles->base;
    if (bytesCount == (uint64_t)-1) {
      bytesCount = handles->bytesCount - bytesFirst;
    }

    REDGPU_2_EXPECTWG((bytesFirst + bytesCount) <= handles->bytesCount);
  }

  // TODO(Constantine)(Dec 5, 2026): Use vfBatchBeginEx() instead, to execute work on specific queues.
  uint64_t batchId = np(vfBatchBegin,
    context, context,
    existing_batch_id, 0,
    batch_info, NULL,
    optional_debug_name, NULL,
    optional_file, optionalFile,
    optional_line, optionalLine
  );
  RedCopyArrayRange copyRange = {0};
  copyRange.arrayRBytesFirst = bytesFirst;
  copyRange.arrayWBytesFirst = bytesFirst;
  copyRange.bytesCount       = bytesCount;
  np(vfBatchStorageCopyRaw,
    context, context,
    batch_id, batchId,
    from_storage_raw, handles->array.handle,
    to_storage_raw, handles->arrayReadback.handle,
    range, &copyRange,
    optional_file, optionalFile,
    optional_line, optionalLine
  );
  vfBatchBarrierCpuReadback(context, batchId, optionalFile, optionalLine);
  vfBatchEnd(context, batchId, optionalFile, optionalLine);

  return batchId;
}

VFE_REBAR_API_PRE uint64_t VFE_REBAR_API_POST vfeEmuReBARReadbackBatch(gpu_handle_context_t context, VfeReBARMallocShared * handles, unsigned char * pointerStart, uint64_t bytesCount) {
  return vfeEmuReBARReadbackBatchFL(context, handles, pointerStart, bytesCount, NULL, 0);
}
