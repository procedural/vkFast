VFE_REBAR_API_PRE void * VFE_REBAR_API_POST vfeReBARMallocSharedFL(gpu_handle_context_t context, uint64_t bytesCount, VfeReBARMallocShared * outHandles, const char * optionalFile, int optionalLine) {

}

VFE_REBAR_API_PRE void * VFE_REBAR_API_POST vfeReBARMallocShared(gpu_handle_context_t context, uint64_t bytesCount, VfeReBARMallocShared * outHandles) {
  return vfeReBARMallocSharedFL(context, bytesCount, outHandles, NULL, 0);
}

VFE_REBAR_API_PRE void VFE_REBAR_API_POST vfeReBARFreeShared(gpu_handle_context_t context, VfeReBARMallocShared * handles) {

}

// NOTE(Constantine)(Dec 5, 2026): Emulation-related ReBAR procedures for dGPUs that don't support ReBAR feature:

VFE_REBAR_API_PRE void * VFE_REBAR_API_POST vfeEmuReBARMallocSharedReadbackOnlyFL(gpu_handle_context_t context, uint64_t bytesCount, VfeReBARMallocShared * outHandles, const char * optionalFile, int optionalLine) {

}

VFE_REBAR_API_PRE void * VFE_REBAR_API_POST vfeEmuReBARMallocSharedReadbackOnly(gpu_handle_context_t context, uint64_t bytesCount, VfeReBARMallocShared * outHandles) {
  return vfeEmuReBARMallocSharedReadbackOnlyFL(context, bytesCount, outHandles, NULL, 0);
}

VFE_REBAR_API_PRE void * VFE_REBAR_API_POST vfeEmuReBARMallocSharedWithReadbackFL(gpu_handle_context_t context, uint64_t bytesCount, VfeReBARMallocShared * outHandles, const char * optionalFile, int optionalLine) {

}

VFE_REBAR_API_PRE void * VFE_REBAR_API_POST vfeEmuReBARMallocSharedWithReadback(gpu_handle_context_t context, uint64_t bytesCount, VfeReBARMallocShared * outHandles) {
  return vfeEmuReBARMallocSharedWithReadbackFL(context, bytesCount, outHandles, NULL, 0);
}

VFE_REBAR_API_PRE void VFE_REBAR_API_POST vfeEmuReBARUploadFL(gpu_handle_context_t context, VfeReBARMallocShared * handles, unsigned char * pointerStart, uint64_t bytesCount, const char * optionalFile, int optionalLine) {

}

VFE_REBAR_API_PRE void VFE_REBAR_API_POST vfeEmuReBARUpload(gpu_handle_context_t context, VfeReBARMallocShared * handles, unsigned char * pointerStart, uint64_t bytesCount) {
  vfeEmuReBARUploadFL(context, handles, pointerStart, bytesCount, NULL, 0);
}

VFE_REBAR_API_PRE void VFE_REBAR_API_POST vfeEmuReBARReadbackFL(gpu_handle_context_t context, VfeReBARMallocShared * handles, unsigned char * pointerStart, uint64_t bytesCount, const char * optionalFile, int optionalLine) {

}

VFE_REBAR_API_PRE void VFE_REBAR_API_POST vfeEmuReBARReadback(gpu_handle_context_t context, VfeReBARMallocShared * handles, unsigned char * pointerStart, uint64_t bytesCount) {
  vfeEmuReBARReadbackFL(context, handles, pointerStart, bytesCount, NULL, 0);
}

VFE_REBAR_API_PRE uint64_t VFE_REBAR_API_POST vfeEmuReBARUploadBatchFL(gpu_handle_context_t context, VfeReBARMallocShared * handles, unsigned char * pointerStart, uint64_t bytesCount, const char * optionalFile, int optionalLine) {

}

VFE_REBAR_API_PRE uint64_t VFE_REBAR_API_POST vfeEmuReBARUploadBatch(gpu_handle_context_t context, VfeReBARMallocShared * handles, unsigned char * pointerStart, uint64_t bytesCount) {
  return vfeEmuReBARUploadBatchFL(context, handles, pointerStart, bytesCount, NULL, 0);
}

VFE_REBAR_API_PRE uint64_t VFE_REBAR_API_POST vfeEmuReBARReadbackBatchFL(gpu_handle_context_t context, VfeReBARMallocShared * handles, unsigned char * pointerStart, uint64_t bytesCount, const char * optionalFile, int optionalLine) {

}

VFE_REBAR_API_PRE uint64_t VFE_REBAR_API_POST vfeEmuReBARReadbackBatch(gpu_handle_context_t context, VfeReBARMallocShared * handles, unsigned char * pointerStart, uint64_t bytesCount) {
  return vfeEmuReBARReadbackBatchFL(context, handles, pointerStart, bytesCount, NULL, 0);
}
