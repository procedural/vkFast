#pragma once

#include "cimgui.h"
#if defined(VKFAST_EXTRA_INCLUDED_GLFW3_TO_SDL3)
  #include "../GLFW3 to SDL3/vkfast_extra_glfw3_to_sdl3.h"
#endif

typedef enum ImguiKey {
  IMGUI_KEY_TAB,
  IMGUI_KEY_LEFT,
  IMGUI_KEY_RIGHT,
  IMGUI_KEY_UP,
  IMGUI_KEY_DOWN,
  IMGUI_KEY_PAGE_UP,
  IMGUI_KEY_PAGE_DOWN,
  IMGUI_KEY_HOME,
  IMGUI_KEY_END,
  IMGUI_KEY_DELETE,
  IMGUI_KEY_BACKSPACE,
  IMGUI_KEY_ENTER,
  IMGUI_KEY_ESCAPE,
  IMGUI_KEY_A,
  IMGUI_KEY_C,
  IMGUI_KEY_V,
  IMGUI_KEY_X,
  IMGUI_KEY_Y,
  IMGUI_KEY_Z,
  IMGUI_KEY_COUNT,
} ImguiKey;

typedef enum ImguiColor {
  IMGUI_COLOR_TEXT,
  IMGUI_COLOR_TEXT_DISABLED,
  IMGUI_COLOR_WINDOW_BACKGROUND,
  IMGUI_COLOR_CHILD_WINDOW_BACKGROUND,
  IMGUI_COLOR_POPUP_BACKGROUND,
  IMGUI_COLOR_BORDER,
  IMGUI_COLOR_BORDER_SHADOW,
  IMGUI_COLOR_FRAME_BACKGROUND,
  IMGUI_COLOR_FRAME_BACKGROUND_HOVERED,
  IMGUI_COLOR_FRAME_BACKGROUND_ACTIVE,
  IMGUI_COLOR_TITLE_BACKGROUND,
  IMGUI_COLOR_TITLE_BACKGROUND_COLLAPSED,
  IMGUI_COLOR_TITLE_BACKGROUND_ACTIVE,
  IMGUI_COLOR_MENU_BAR_BACKGROUND,
  IMGUI_COLOR_SCROLLBAR_BACKGROUND,
  IMGUI_COLOR_SCROLLBAR_GRAB,
  IMGUI_COLOR_SCROLLBAR_GRAB_HOVERED,
  IMGUI_COLOR_SCROLLBAR_GRAB_ACTIVE,
  IMGUI_COLOR_COMBO_BACKGROUND,
  IMGUI_COLOR_CHECK_MARK,
  IMGUI_COLOR_SLIDER_GRAB,
  IMGUI_COLOR_SLIDER_GRAB_ACTIVE,
  IMGUI_COLOR_BUTTON,
  IMGUI_COLOR_BUTTON_HOVERED,
  IMGUI_COLOR_BUTTON_ACTIVE,
  IMGUI_COLOR_HEADER,
  IMGUI_COLOR_HEADER_HOVERED,
  IMGUI_COLOR_HEADER_ACTIVE,
  IMGUI_COLOR_COLUMN,
  IMGUI_COLOR_COLUMN_HOVERED,
  IMGUI_COLOR_COLUMN_ACTIVE,
  IMGUI_COLOR_RESIZE_GRIP,
  IMGUI_COLOR_RESIZE_GRIP_HOVERED,
  IMGUI_COLOR_RESIZE_GRIP_ACTIVE,
  IMGUI_COLOR_CLOSE_BUTTON,
  IMGUI_COLOR_CLOSE_BUTTON_HOVERED,
  IMGUI_COLOR_CLOSE_BUTTON_ACTIVE,
  IMGUI_COLOR_PLOT_LINES,
  IMGUI_COLOR_PLOT_LINES_HOVERED,
  IMGUI_COLOR_PLOT_HISTOGRAM,
  IMGUI_COLOR_PLOT_HISTOGRAM_HOVERED,
  IMGUI_COLOR_TEXT_SELECTED_BACKGROUND,
  IMGUI_COLOR_MODAL_WINDOW_DARKENING,
  IMGUI_COLOR_COUNT,
} ImguiColor;

typedef struct ImVec2 {
  float x;
  float y;
} ImVec2;

typedef struct ImVec3 {
  float x;
  float y;
  float z;
} ImVec3;

typedef struct ImVec4 {
  float x;
  float y;
  float z;
  float w;
} ImVec4;

typedef struct ImguiDrawData {
  bool                 isValid;
  struct ImDrawList ** commandLists;
  int                  commandListsCount;
  int                  totalVertexCount;
  int                  totalIndexCount;
} ImguiDrawData;

typedef struct ImguiIO {
  ImVec2               displaySize;
  float                deltaTime;
  float                iniSavingRate;
  char *               iniFilename;
  char *               logFilename;
  float                mouseDoubleClickTime;
  float                mouseDoubleClickMaxDistance;
  float                mouseDragThreshold;
  int                  keyMap[19];
  float                keyRepeatDelay;
  float                keyRepeatRate;
  void *               userData;
  struct ImFontAtlas * fonts;
  float                fontGlobalScale;
  bool                 fontAllowUserScaling;
  ImVec2               displayFramebufferScale;
  ImVec2               displayVisibleMin;
  ImVec2               displayVisibleMax;
  bool                 osxBehaviors;
  void               (*renderDrawLists)(ImguiDrawData * drawData);
  char *             (*getClipboardText)();
  void               (*setClipboardText)(char * text);
  void *             (*memoryAllocate)(size_t bytesCount);
  void               (*memoryFree)(void * pointer);
  void               (*setInputScreenPosition)(int x, int y);
  void *               windowHandle;
  ImVec2               mousePosition;
  bool                 mouseDown[5];
  float                mouseWheel;
  bool                 mouseDrawCursor;
  bool                 keyCtrl;
  bool                 keyShift;
  bool                 keyAlt;
  bool                 keySuper;
  bool                 keysDown[512];
  unsigned short       inputCharacters[17];
  bool                 wantCaptureMouse;
  bool                 wantCaptureKeyboard;
  bool                 wantTextInput;
  float                framerate;
  int                  metricsAllocations;
  int                  metricsRenderVertices;
  int                  metricsRenderIndices;
  int                  metricsActiveWindows;
  ImVec2               mousePositionPrevious;
  ImVec2               mouseDelta;
  bool                 mouseClicked[5];
  ImVec2               mouseClickedPosition[5];
  float                mouseClickedTime[5];
  bool                 mouseDoubleClicked[5];
  bool                 mouseReleased[5];
  bool                 mouseDownOwned[5];
  float                mouseDownDuration[5];
  float                mouseDownDurationPrevious[5];
  float                mouseDragMaxDistanceSquared[5];
  float                keysDownDuration[512];
  float                keysDownDurationPrevious[512];
} ImguiIO;

typedef struct ImguiDrawCommand {
  int                  elementsCount;
  ImVec4               clipRectangle;
  void *               data;
  ImDrawCallback       userCallback;
  void *               userCallbackData;
} ImguiDrawCommand;

typedef struct ImguiDrawVertex {
  ImVec2               position;
  ImVec2               uv;
  unsigned             color;
} ImguiDrawVertex;

typedef struct ImguiStyle {
  float                alpha;
  ImVec2               windowPadding;
  ImVec2               windowMinSize;
  float                windowRounding;
  ImVec2               windowTitleAlignment;
  float                childWindowRounding;
  ImVec2               framePadding;
  float                frameRounding;
  ImVec2               itemSpacing;
  ImVec2               itemInnerSpacing;
  ImVec2               touchExtraPadding;
  float                indentSpacing;
  float                columnsMinSpacing;
  float                scrollbarSize;
  float                scrollbarRounding;
  float                grabMinSize;
  float                grabRounding;
  ImVec2               buttonTextAlignment;
  ImVec2               displayWindowPadding;
  ImVec2               displaySafeAreaPadding;
  bool                 antialiasedLines;
  bool                 antialiasedShapes;
  float                curveTessellationTolerance;
  ImVec4               colors[43];
} ImguiStyle;

typedef struct ImguiState {
  GLFWwindow *            window;
  gpu_handle_context_t    gpuContext;
  ReiiMeshState           gpuMeshState;
  ReiiHandleTextureMemory gpuFontAtlasTextureMemory;
  RedStructMemberArray    gpuFontAtlasScratchBufferStorageRaw;
  void *                  gpuFontAtlasScratchBufferPtr;
  uint64_t                gpuFontAtlasScratchBufferPtrMaxBytesCount;
  ReiiHandleTexture       gpuFontAtlas;
  RedHandleSampler        gpuSampler;
  uint64_t                gpuBatch;
  ReiiHandleCommandList   gpuCommandList;
  uint64_t                gpuMaxNewBindingsSetsCount;
  RedStructMemberArray    gpuDynamicMeshPositionStorageRaw;
  CtUniStack              gpuDynamicMeshPositionStack;
  RedStructMemberArray    gpuDynamicMeshColorStorageRaw;
  CtUniStack              gpuDynamicMeshColorStack;
  Red2Output *            gpuMutableOutputsArray;
  ReiiHandleTexture *     gpuOutputTexture;
  gpu_thread_t *          gpuThread;
  unsigned                gpuOptionalQueueFamilyIndex;
  RedHandleQueue          gpuOptionalQueue;
  double                  time;
  float                   mouseWheel;
  int                     mousePressed[3];
  ReiiBool32              processInputs;
} ImguiState;

ImguiState   globalImguiStateData = {0};
ImguiState * globalImguiState     = &globalImguiStateData;

static ImVec4 imguiUnpackUnorm4x8(unsigned p) {
  ImVec4 color;
  color.x = ((p & 0x000000FF)      ) / 255.f;
  color.y = ((p & 0x0000FF00) >> 8 ) / 255.f;
  color.z = ((p & 0x00FF0000) >> 16) / 255.f;
  color.w = ((p & 0xFF000000) >> 24) / 255.f;
  return color;
}

static CtUniStack imguiOffsetStorageRaw(RedStructMemberArray * storageRaw, CtUniStack * storageRawStack, uint64_t bytesOffset, const char * optionalFile, int optionalLine) {
  REDGPU_2_EXPECTFL(bytesOffset <= storageRaw->arrayRangeBytesCount);

  storageRaw->arrayRangeBytesFirst += bytesOffset;
  storageRaw->arrayRangeBytesCount -= bytesOffset;

  CtUniStack stackOffsettedView = {0};
  // NOTE(Constantine): storageRawStack must be of size storageRaw->arrayRangeBytesCount.
  ctUniStackViewFL(storageRawStack, bytesOffset, storageRaw->arrayRangeBytesCount, &stackOffsettedView, optionalFile, optionalLine);

  return stackOffsettedView;
}

void imguiRenderDrawList(ImguiDrawData * drawData) {
  ImguiIO * io = (ImguiIO *)igGetIO();

  float windowWidth  = io->displaySize.x * io->displayFramebufferScale.x;
  float windowHeight = io->displaySize.y * io->displayFramebufferScale.y;
  if (windowWidth == 0 || windowHeight == 0) {
    return;
  }
  ImDrawData_ScaleClipRects((struct ImDrawData *)drawData, io->displayFramebufferScale);

  gpu_batch_info_t bindings_info = {0};
  bindings_info.max_new_bindings_sets_count = globalImguiState->gpuMaxNewBindingsSetsCount;
  bindings_info.max_storage_binds_count     = 2 * globalImguiState->gpuMaxNewBindingsSetsCount;
  bindings_info.max_texture_ro_binds_count  = 1 * globalImguiState->gpuMaxNewBindingsSetsCount;
  bindings_info.max_sampler_binds_count     = 1; // NOTE(Constantine): Intentionally not multiplying by num_of_structs_to_allocate: samplers are global, not per-struct.
  if (globalImguiState->gpuOptionalQueue == NULL) {
    globalImguiState->gpuBatch = vfBatchBegin(globalImguiState->gpuContext, globalImguiState->gpuBatch, &bindings_info, NULL, __FILE__, __LINE__);
  } else {
    globalImguiState->gpuBatch = vfBatchBeginEx(globalImguiState->gpuContext, globalImguiState->gpuBatch, &bindings_info, globalImguiState->gpuOptionalQueueFamilyIndex, NULL, __FILE__, __LINE__);
  }
  ReiiHandleCommandList * list = &globalImguiState->gpuCommandList;
  list->batch_id = globalImguiState->gpuBatch;
  reiiCommandListReset(globalImguiState->gpuContext, list);
  reiiCommandSetViewportEx(globalImguiState->gpuContext, list, 0, 0, windowWidth, windowHeight, 0, 1);
  reiiCommandMeshSetState(globalImguiState->gpuContext, list, &globalImguiState->gpuMeshState, NULL);
  reiiCommandBindSamplers(globalImguiState->gpuContext, list, 1, &globalImguiState->gpuSampler);
  uint64_t meshPosPtrOffset = 0;
  uint64_t meshColPtrOffset = 0;
  for (int commandListIndex = 0; commandListIndex < drawData->commandListsCount; commandListIndex += 1) {
    struct ImDrawList * commandList     = drawData->commandLists[commandListIndex];
    ImguiDrawVertex   * pointerVertices = (ImguiDrawVertex *)((void *)ImDrawList_GetVertexPtr(commandList, 0));
    unsigned          * pointerIndices  = (unsigned *)((void *)ImDrawList_GetIndexPtr(commandList, 0));
    for (int commandIndex = 0; commandIndex < ImDrawList_GetCmdSize(commandList); commandIndex += 1) {
      ImguiDrawCommand * command = (ImguiDrawCommand *)ImDrawList_GetCmdPtr(commandList, commandIndex);
      if (command->userCallback != NULL) {
        command->userCallback((struct ImDrawList *)commandList, (struct ImDrawCmd *)command);
      } else {
        // Project scissor/clipping rectangles into framebuffer space
        ImVec2 clip_min = {command->clipRectangle.x, command->clipRectangle.y};
        ImVec2 clip_max = {command->clipRectangle.z, command->clipRectangle.w};
        // Clamp to viewport as vkCmdSetScissor() won't accept values that are off bounds
        if (clip_min.x < 0.0f) { clip_min.x = 0.0f; }
        if (clip_min.y < 0.0f) { clip_min.y = 0.0f; }
        if (clip_max.x > windowWidth)  { clip_max.x = (float)windowWidth;  }
        if (clip_max.y > windowHeight) { clip_max.y = (float)windowHeight; }
        if (clip_max.x <= clip_min.x || clip_max.y <= clip_min.y) {
          pointerIndices += command->elementsCount; // NOTE(Constantine)(Nov 28, 2026): Oh wow, the lack of this line here was a tricky bug to find. :D
          continue;
        }
        reiiCommandSetScissor(globalImguiState->gpuContext, list, clip_min.x, clip_min.y, clip_max.x - clip_min.x, clip_max.y - clip_min.y);
        ReiiHandleTexture * textureToBind = (ReiiHandleTexture *)(intptr_t)command->data;
        RedStructDeclarationMember slots[3] = {0};
        slots[0].slot            = 0;
        slots[0].type            = RED_STRUCT_MEMBER_TYPE_ARRAY_RO_RW;
        slots[0].count           = 1;
        slots[0].visibleToStages = RED_VISIBLE_TO_STAGE_BITFLAG_VERTEX;
        slots[1].slot            = 1;
        slots[1].type            = RED_STRUCT_MEMBER_TYPE_ARRAY_RO_RW;
        slots[1].count           = 1;
        slots[1].visibleToStages = RED_VISIBLE_TO_STAGE_BITFLAG_VERTEX;
        slots[2].slot            = 2;
        slots[2].type            = RED_STRUCT_MEMBER_TYPE_TEXTURE_RO;
        slots[2].count           = 1;
        slots[2].visibleToStages = RED_VISIBLE_TO_STAGE_BITFLAG_FRAGMENT;
        reiiCommandBindNewBindingsSet(globalImguiState->gpuContext, list, countof(slots), slots);
        RedStructMemberArray meshPosStorageRawOffsetted = globalImguiState->gpuDynamicMeshPositionStorageRaw;
        RedStructMemberArray meshColStorageRawOffsetted = globalImguiState->gpuDynamicMeshColorStorageRaw;
        CtUniStack meshPosStack = imguiOffsetStorageRaw(&meshPosStorageRawOffsetted, &globalImguiState->gpuDynamicMeshPositionStack, meshPosPtrOffset, __FILE__, __LINE__);
        CtUniStack meshColStack = imguiOffsetStorageRaw(&meshColStorageRawOffsetted, &globalImguiState->gpuDynamicMeshColorStack, meshColPtrOffset, __FILE__, __LINE__);
        reiiCommandBindStorageRaw(globalImguiState->gpuContext, list, 0, 1, &meshPosStorageRawOffsetted);
        reiiCommandBindStorageRaw(globalImguiState->gpuContext, list, 1, 1, &meshColStorageRawOffsetted);
        RedStructMemberTexture texture = {0};
        texture.sampler = NULL;
        texture.texture = textureToBind->texture;
        texture.setTo1  = 1;
        reiiCommandBindTextureRO(globalImguiState->gpuContext, list, 2, 1, &texture);
        reiiCommandBindNewBindingsEnd(globalImguiState->gpuContext, list);
        reiiCommandRenderTargetSet(globalImguiState->gpuContext, list, NULL, globalImguiState->gpuOutputTexture, globalImguiState->gpuOutputTexture->texture);
        for (unsigned i = 0; i < command->elementsCount; i += 1) {
          unsigned index = pointerIndices[i];

          float xformWidth  = 2.f / windowWidth;
          float xformHeight = 2.f /-windowHeight;
          float positionX   = pointerVertices[index].position.x * xformWidth  - 1.f;
          float positionY   = pointerVertices[index].position.y * xformHeight + 1.f;

          volatile ReiiVec4 * meshPos = ctUniStackPushFL(&meshPosStack, sizeof(ReiiVec4), __FILE__, __LINE__);
          meshPos->x = positionX;
          meshPos->y = positionY;
          meshPos->z = pointerVertices[index].uv.x;
          meshPos->w = pointerVertices[index].uv.y;
          meshPosPtrOffset += 1 * sizeof(ReiiVec4);

          ImVec4 color = imguiUnpackUnorm4x8(pointerVertices[index].color);

          volatile ReiiVec4 * meshCol = ctUniStackPushFL(&meshColStack, sizeof(ReiiVec4), __FILE__, __LINE__);
          meshCol->r = color.x;
          meshCol->g = color.y;
          meshCol->b = color.z;
          meshCol->a = color.w;
          meshColPtrOffset += 1 * sizeof(ReiiVec4);
        }
        reiiCommandMeshLaunchThreads(globalImguiState->gpuContext, list, 0, command->elementsCount, 0, 1);
        reiiCommandRenderTargetEnd(globalImguiState->gpuContext, list);
      }
      pointerIndices += command->elementsCount;
    }
  }
  vfBatchEnd(globalImguiState->gpuContext, globalImguiState->gpuBatch, __FILE__, __LINE__);

  RedHandleCalls batchRaw = vfBatchGetRawHandle(globalImguiState->gpuContext, globalImguiState->gpuBatch, __FILE__, __LINE__);
  uint64_t wait = 0;
  unsigned array65536[1] = {65536};
  if (globalImguiState->gpuOptionalQueue == NULL) {
    wait = vfAsyncBatchExecuteRaw(globalImguiState->gpuContext, 1, &batchRaw, 1, globalImguiState->gpuThread, array65536, __FILE__, __LINE__);
  } else {
    wait = vfAsyncBatchExecuteRawEx(globalImguiState->gpuContext, globalImguiState->gpuOptionalQueue, 1, &batchRaw, 1, globalImguiState->gpuThread, array65536, __FILE__, __LINE__);
  }
  vfAsyncWaitToFinish(globalImguiState->gpuContext, wait, __FILE__, __LINE__);

  ctUniStackResetFL(&globalImguiState->gpuDynamicMeshPositionStack, __FILE__, __LINE__);
  ctUniStackResetFL(&globalImguiState->gpuDynamicMeshColorStack, __FILE__, __LINE__);
}

char * imguiGLFW3ClipboardTextGet() {
  return (char *)glfwGetClipboardString(globalImguiState->window);
}

void imguiGLFW3ClipboardTextSet(char * text) {
  glfwSetClipboardString(globalImguiState->window, text);
}

void imguiGLFW3MouseButtonCallback(GLFWwindow * window, int button, int action, int mods) {
  if (globalImguiState->processInputs == 0) {
    return;
  }
  if (action == GLFW_PRESS && button >= 0 && button < 3) {
    globalImguiState->mousePressed[button] = 1;
  }
}

void imguiGLFW3ScrollCallback(GLFWwindow * window, double xoffset, double yoffset) {
  ImguiIO * io = (ImguiIO *)igGetIO();
  if (globalImguiState->processInputs == 0) {
    globalImguiState->mouseWheel = 0;
    return;
  }
  globalImguiState->mouseWheel = (float)yoffset;
}

void imguiGLFW3KeyCallback(GLFWwindow * window, int key, int keycode, int action, int mods) {
  ImguiIO * io = (ImguiIO *)igGetIO();
  if (globalImguiState->processInputs == 0) {
    io->keysDown[key] = 0;
    io->keyCtrl  = 0;
    io->keyShift = 0;
    io->keyAlt   = 0;
    io->keySuper = 0;
    return;
  }
  if (action == GLFW_PRESS) {
    io->keysDown[key] = 1;
  }
  if (action == GLFW_RELEASE) {
    io->keysDown[key] = 0;
  }
  io->keyCtrl  = io->keysDown[GLFW_KEY_LEFT_CONTROL] || io->keysDown[GLFW_KEY_RIGHT_CONTROL];
  io->keyShift = io->keysDown[GLFW_KEY_LEFT_SHIFT]   || io->keysDown[GLFW_KEY_RIGHT_SHIFT];
  io->keyAlt   = io->keysDown[GLFW_KEY_LEFT_ALT]     || io->keysDown[GLFW_KEY_RIGHT_ALT];
  io->keySuper = io->keysDown[GLFW_KEY_LEFT_SUPER]   || io->keysDown[GLFW_KEY_RIGHT_SUPER];
}

void imguiGLFW3CharCallback(GLFWwindow * window, unsigned int c) {
  if (globalImguiState->processInputs == 0) {
    return;
  }
  if (c > 0 && c < 0x10000) {
    ImGuiIO_AddInputCharacter((unsigned short)c);
  }
}

static void imguiCreateFontTexture() {
  ImguiIO * io = (ImguiIO *)igGetIO();

  unsigned char * data = NULL;
  int width  = 0;
  int height = 0;
  int bpp    = 0;
  ImFontAtlas_GetTexDataAsRGBA32(io->fonts, &data, &width, &height, &bpp);

  reiiCreateTextureFromTextureMemory(globalImguiState->gpuContext, &globalImguiState->gpuFontAtlasTextureMemory, REII_TEXTURE_BINDING_2D, &globalImguiState->gpuFontAtlas);
  reiiTextureSetStateMipmap(globalImguiState->gpuContext, REII_TEXTURE_BINDING_2D, &globalImguiState->gpuFontAtlas, 0);
  reiiTextureSetStateMipmapLevelsCount(globalImguiState->gpuContext, REII_TEXTURE_BINDING_2D, &globalImguiState->gpuFontAtlas, 1);
  REDGPU_2_EXPECTFL(globalImguiState->gpuFontAtlasScratchBufferPtrMaxBytesCount                >= (width * height * bpp));
  REDGPU_2_EXPECTFL(globalImguiState->gpuFontAtlasScratchBufferStorageRaw.arrayRangeBytesCount >= (width * height * bpp));
  memcpy(globalImguiState->gpuFontAtlasScratchBufferPtr, data, width * height * bpp);
  unsigned array65536[1] = {65536};
  reiiTextureDefineAndCopyFromCpu(globalImguiState->gpuContext, REII_TEXTURE_BINDING_2D, &globalImguiState->gpuFontAtlas, 0, REII_TEXTURE_TEXEL_FORMAT_RGBA, width, height, REII_TEXTURE_TEXEL_FORMAT_RGBA, REII_TEXTURE_TEXEL_TYPE_U8, 4, &globalImguiState->gpuFontAtlasScratchBufferStorageRaw, 1, globalImguiState->gpuThread, array65536);

  ImFontAtlas_SetTexID(io->fonts, (void *)(intptr_t)&globalImguiState->gpuFontAtlas);
}

static void imguiCreateDeviceObjects() {
  #include "imgui_shader.vs.h"
  #include "imgui_shader.fs.h"
  gpu_program_info_t vp = {0};
  vp.program_binary_bytes_count = sizeof(g_main_vs);
  vp.program_binary             = g_main_vs;
  gpu_program_info_t fp = {0};
  fp.program_binary_bytes_count = sizeof(g_main_fs);
  fp.program_binary             = g_main_fs;
  char * vp_string = NULL;
  char * fp_string = NULL;

  globalImguiState->gpuMeshState.rasterizationDepthClampEnable                  = 0;
  globalImguiState->gpuMeshState.rasterizationCullMode                          = REII_CULL_MODE_BACK;
  globalImguiState->gpuMeshState.rasterizationFrontFace                         = REII_FRONT_FACE_CLOCKWISE;
  globalImguiState->gpuMeshState.rasterizationDepthBiasEnable                   = 0;
  globalImguiState->gpuMeshState.rasterizationDepthBiasConstantFactor           = 0;
  globalImguiState->gpuMeshState.rasterizationDepthBiasSlopeFactor              = 0;
  globalImguiState->gpuMeshState.multisampleEnable                              = 0;
  globalImguiState->gpuMeshState.multisampleAlphaToCoverageEnable               = 0;
  globalImguiState->gpuMeshState.multisampleAlphaToOneEnable                    = 0;
  globalImguiState->gpuMeshState.depthTestEnable                                = 0;
  globalImguiState->gpuMeshState.depthTestDepthWriteEnable                      = 0;
  globalImguiState->gpuMeshState.depthTestDepthCompareOp                        = REII_COMPARE_OP_GREATER_OR_EQUAL;
  globalImguiState->gpuMeshState.stencilTestEnable                              = 0;
  globalImguiState->gpuMeshState.stencilTestFrontStencilTestFailOp              = REII_STENCIL_OP_KEEP;
  globalImguiState->gpuMeshState.stencilTestFrontStencilTestPassDepthTestPassOp = REII_STENCIL_OP_KEEP;
  globalImguiState->gpuMeshState.stencilTestFrontStencilTestPassDepthTestFailOp = REII_STENCIL_OP_KEEP;
  globalImguiState->gpuMeshState.stencilTestFrontCompareOp                      = REII_COMPARE_OP_NEVER;
  globalImguiState->gpuMeshState.stencilTestBackStencilTestFailOp               = REII_STENCIL_OP_KEEP;
  globalImguiState->gpuMeshState.stencilTestBackStencilTestPassDepthTestPassOp  = REII_STENCIL_OP_KEEP;
  globalImguiState->gpuMeshState.stencilTestBackStencilTestPassDepthTestFailOp  = REII_STENCIL_OP_KEEP;
  globalImguiState->gpuMeshState.stencilTestBackCompareOp                       = REII_COMPARE_OP_NEVER;
  globalImguiState->gpuMeshState.stencilTestFrontAndBackCompareMask             = 0;
  globalImguiState->gpuMeshState.stencilTestFrontAndBackWriteMask               = 0;
  globalImguiState->gpuMeshState.stencilTestFrontAndBackReference               = 0;
  globalImguiState->gpuMeshState.blendLogicOpEnable                             = 0;
  globalImguiState->gpuMeshState.blendLogicOp                                   = REII_LOGIC_OP_CLEAR;
  globalImguiState->gpuMeshState.blendConstants[0]                              = 0;
  globalImguiState->gpuMeshState.blendConstants[1]                              = 0;
  globalImguiState->gpuMeshState.blendConstants[2]                              = 0;
  globalImguiState->gpuMeshState.blendConstants[3]                              = 0;
  globalImguiState->gpuMeshState.outputColorWriteEnableR                        = 1;
  globalImguiState->gpuMeshState.outputColorWriteEnableG                        = 1;
  globalImguiState->gpuMeshState.outputColorWriteEnableB                        = 1;
  globalImguiState->gpuMeshState.outputColorWriteEnableA                        = 1;
  globalImguiState->gpuMeshState.outputColorBlendEnable                         = 1;
  globalImguiState->gpuMeshState.outputColorBlendColorFactorSource              = REII_BLEND_FACTOR_SOURCE_ALPHA;
  globalImguiState->gpuMeshState.outputColorBlendColorFactorTarget              = REII_BLEND_FACTOR_ONE_MINUS_SOURCE_ALPHA;
  globalImguiState->gpuMeshState.outputColorBlendColorOp                        = REII_BLEND_OP_ADD;
  globalImguiState->gpuMeshState.outputColorBlendAlphaFactorSource              = REII_BLEND_FACTOR_SOURCE_ALPHA;
  globalImguiState->gpuMeshState.outputColorBlendAlphaFactorTarget              = REII_BLEND_FACTOR_ONE_MINUS_SOURCE_ALPHA;
  globalImguiState->gpuMeshState.outputColorBlendAlphaOp                        = REII_BLEND_OP_ADD;
  globalImguiState->gpuMeshState.codeVertex                                     = vp_string;
  globalImguiState->gpuMeshState.codeFragment                                   = fp_string;
  globalImguiState->gpuMeshState.extension                                      = NULL;
  globalImguiState->gpuMeshState.programVertex                                  = vp;
  globalImguiState->gpuMeshState.programFragment                                = fp;
  globalImguiState->gpuMeshState.compileInfo.state_multisample_count            = RED_MULTISAMPLE_COUNT_BITFLAG_1;
  globalImguiState->gpuMeshState.compileInfo.output_depth_stencil_enable        = 0;
  globalImguiState->gpuMeshState.compileInfo.output_depth_stencil_format        = RED_FORMAT_DEPTH_32_FLOAT;
  globalImguiState->gpuMeshState.compileInfo.output_color_format                = RED_FORMAT_RGBA_8_8_8_8_UINT_TO_FLOAT_0_1_GAMMA_CORRECTED;

  RedStructDeclarationMember slots[3] = {0};
  slots[0].slot            = 0;
  slots[0].type            = RED_STRUCT_MEMBER_TYPE_ARRAY_RO_RW;
  slots[0].count           = 1;
  slots[0].visibleToStages = RED_VISIBLE_TO_STAGE_BITFLAG_VERTEX;
  slots[1].slot            = 1;
  slots[1].type            = RED_STRUCT_MEMBER_TYPE_ARRAY_RO_RW;
  slots[1].count           = 1;
  slots[1].visibleToStages = RED_VISIBLE_TO_STAGE_BITFLAG_VERTEX;
  slots[2].slot            = 2;
  slots[2].type            = RED_STRUCT_MEMBER_TYPE_TEXTURE_RO;
  slots[2].count           = 1;
  slots[2].visibleToStages = RED_VISIBLE_TO_STAGE_BITFLAG_FRAGMENT;

  globalImguiState->gpuMeshState.programPipelineInfo.variables_slot        = 3;
  globalImguiState->gpuMeshState.programPipelineInfo.variables_bytes_count = 0;
  globalImguiState->gpuMeshState.programPipelineInfo.struct_members_count  = countof(slots);
  globalImguiState->gpuMeshState.programPipelineInfo.struct_members        = slots;
  globalImguiState->gpuMeshState.programPipelineInfoSamplersCount          = 1;

  reiiMeshStateCompile(globalImguiState->gpuContext, &globalImguiState->gpuMeshState);

  globalImguiState->gpuSampler = reiiCreateSampler(globalImguiState->gpuContext, NULL, REII_SAMPLER_FILTERING_LINEAR, REII_SAMPLER_FILTERING_LINEAR, REII_SAMPLER_BEHAVIOR_OUTSIDE_TEXTURE_COORDINATE_REPEAT, REII_SAMPLER_BEHAVIOR_OUTSIDE_TEXTURE_COORDINATE_REPEAT, 1);

  imguiCreateFontTexture();
}

static void imguiNewFrame() {
  ImguiIO * io = (ImguiIO *)igGetIO();

  int w = 0;
  int h = 0;
  int displayW = 0;
  int displayH = 0;
  glfwGetWindowSize(globalImguiState->window, &w, &h);
  glfwGetFramebufferSize(globalImguiState->window, &displayW, &displayH);
  io->displaySize = REDGPU_32_STRUCT(ImVec2, (float)w, (float)h);
  io->displayFramebufferScale = REDGPU_32_STRUCT(ImVec2, w > 0 ? ((float)displayW / w) : 0, h > 0 ? ((float)displayH / h) : 0);

  #ifdef VKFAST_EXTRA_INCLUDED_GLFW3_TO_SDL3
  double frequency = (double)SDL_GetPerformanceFrequency(); // https://github.com/ocornut/imgui/blob/master/backends/imgui_impl_sdl3.cpp
  double currentTime = (double)SDL_GetPerformanceCounter();
  #else
  double frequency = 1.0;
  double currentTime = glfwGetTime();
  #endif
  io->deltaTime = globalImguiState->time > 0.0 ? (float)((currentTime - globalImguiState->time) / frequency) : (float)(1.0f / 60.0f);
  globalImguiState->time = currentTime;

  if (globalImguiState->processInputs == 1 && glfwGetWindowAttrib(globalImguiState->window, GLFW_FOCUSED)) {
    double mouse_x = 0;
    double mouse_y = 0;
    glfwGetCursorPos(globalImguiState->window, &mouse_x, &mouse_y);
    io->mousePosition = REDGPU_32_STRUCT(ImVec2, (float)mouse_x, (float)mouse_y);
  } else {
    io->mousePosition = REDGPU_32_STRUCT(ImVec2, -1.f, -1.f);
  }

  for (int i = 0; i < 3; i += 1) {
    if (globalImguiState->processInputs == 1) {
      io->mouseDown[i] = globalImguiState->mousePressed[i] == 1 || glfwGetMouseButton(globalImguiState->window, i) != 0; // If a mouse press event came, always pass it as "mouse held this frame", so we don't miss click-release events that are shorter than 1 frame.
    } else {
      io->mouseDown[i] = 0;
    }
    globalImguiState->mousePressed[i] = 0;
  }

  io->mouseWheel = globalImguiState->mouseWheel;
  globalImguiState->mouseWheel = 0;

  igNewFrame();
}

static void imguiInvalidateFontTexture() {
  ImguiIO * io = (ImguiIO *)igGetIO();
  reiiDestroyEx(globalImguiState->gpuContext, GPU_EXTRA_REII_DESTROY_TYPE_TEXTURE, &globalImguiState->gpuFontAtlas);
  reiiResetTextureMemory(globalImguiState->gpuContext, &globalImguiState->gpuFontAtlasTextureMemory);
  ImFontAtlas_SetTexID(io->fonts, 0);
}

static void imguiInvalidateDeviceObjects() {
  ImguiIO * io = (ImguiIO *)igGetIO();
  imguiInvalidateFontTexture();
  reiiDestroyEx(globalImguiState->gpuContext, GPU_EXTRA_REII_DESTROY_TYPE_COMMAND_LIST, &globalImguiState->gpuCommandList);
  reiiDestroyEx(globalImguiState->gpuContext, GPU_EXTRA_REII_DESTROY_TYPE_SAMPLER, globalImguiState->gpuSampler);
  reiiDestroyEx(globalImguiState->gpuContext, GPU_EXTRA_REII_DESTROY_TYPE_MESH_STATE, &globalImguiState->gpuMeshState);
  uint64_t ids[] = {
    globalImguiState->gpuBatch,
  };
  vfIdDestroy(countof(ids), ids, __FILE__, __LINE__);
}

static void imguiDeinit() {
  imguiInvalidateDeviceObjects();
  igShutdown();
  ImguiState defaults = {0};
  globalImguiState[0] = defaults;
}

npf(static void, imguiInit,
  GLFWwindow *            ,window,
  gpu_handle_context_t    ,context,
  ReiiHandleTextureMemory ,fontAtlasTextureMemory,
  RedStructMemberArray    ,fontAtlasScratchBufferStorageRaw,
  void *                  ,fontAtlasScratchBufferPtr,
  uint64_t                ,fontAtlasScratchBufferPtrMaxBytesCount,
  uint64_t                ,maxNewBindingsSetsCount,
  RedStructMemberArray    ,dynamicMeshPositionStorageRaw,
  CtUniStack              ,dynamicMeshPositionStack,
  RedStructMemberArray    ,dynamicMeshColorStorageRaw,
  CtUniStack              ,dynamicMeshColorStack,
  uint64_t                ,mutableOutputsArrayMaxCapacity,
  Red2Output *            ,mutableOutputsArray,
  ReiiHandleTexture *     ,outputTexture,
  gpu_thread_t *          ,gpuThread,
  unsigned                ,optionalQueueFamilyIndex,
  RedHandleQueue          ,optionalQueue
)
{
  const int REII_DEAR_IMGUI_2016_REQUIRED_GPU_STRUCT_MEMBER_BINDING_ALIGNMENT = 4;
  {
    vf_handle_context_t * ctx = (vf_handle_context_t *)context;
    REDGPU_2_EXPECTFL(ctx->gpuInfo->minArrayRORWStructMemberRangeBytesAlignment == REII_DEAR_IMGUI_2016_REQUIRED_GPU_STRUCT_MEMBER_BINDING_ALIGNMENT || !"REII Dear ImGui 2016 requires a certain GPU struct member binding alignment for reiiCommandBindStorageRaw() calls to work as expected.");
    // NOTE(Constantine):
    // For Intel GPUs on Windows that have gpuInfo->minArrayRORWStructMemberRangeBytesAlignment == 64,
    // I can later add commits to push empty values to vertex data universal stacks to align as needed.
  }

  ImguiIO * io = (ImguiIO *)igGetIO();

  REDGPU_2_EXPECTFL(fontAtlasScratchBufferStorageRaw.array != NULL);
  REDGPU_2_EXPECTFL(fontAtlasScratchBufferPtr != NULL);
  REDGPU_2_EXPECTFL(fontAtlasScratchBufferPtrMaxBytesCount > 0);
  REDGPU_2_EXPECTFL(dynamicMeshPositionStorageRaw.array != NULL);
  REDGPU_2_EXPECTFL(dynamicMeshPositionStack.base != NULL);
  REDGPU_2_EXPECTFL(dynamicMeshPositionStack.bytesCountMax > 0);
  REDGPU_2_EXPECTFL(dynamicMeshColorStorageRaw.array != NULL);
  REDGPU_2_EXPECTFL(dynamicMeshColorStack.base != NULL);
  REDGPU_2_EXPECTFL(dynamicMeshColorStack.bytesCountMax > 0);

  globalImguiState->window                                    = window;
  globalImguiState->gpuContext                                = context;
  globalImguiState->gpuFontAtlasTextureMemory                 = fontAtlasTextureMemory;
  globalImguiState->gpuFontAtlasScratchBufferStorageRaw       = fontAtlasScratchBufferStorageRaw;
  globalImguiState->gpuFontAtlasScratchBufferPtr              = fontAtlasScratchBufferPtr;
  globalImguiState->gpuFontAtlasScratchBufferPtrMaxBytesCount = fontAtlasScratchBufferPtrMaxBytesCount;
  globalImguiState->gpuMaxNewBindingsSetsCount                = maxNewBindingsSetsCount;
  globalImguiState->gpuDynamicMeshPositionStorageRaw          = dynamicMeshPositionStorageRaw; // NOTE(Constantine): A copy of the raw storage struct.
  globalImguiState->gpuDynamicMeshPositionStack               = dynamicMeshPositionStack;      // NOTE(Constantine): A copy of the stack struct, stack resets are local to imgui.
  globalImguiState->gpuDynamicMeshColorStorageRaw             = dynamicMeshColorStorageRaw;    // NOTE(Constantine): A copy of the raw storage struct.
  globalImguiState->gpuDynamicMeshColorStack                  = dynamicMeshColorStack;         // NOTE(Constantine): A copy of the stack struct, stack resets are local to imgui.
  globalImguiState->gpuMutableOutputsArray                    = mutableOutputsArray;
  globalImguiState->gpuOutputTexture                          = outputTexture;
  globalImguiState->gpuThread                                 = gpuThread;
  globalImguiState->gpuOptionalQueueFamilyIndex               = optionalQueueFamilyIndex;
  globalImguiState->gpuOptionalQueue                          = optionalQueue;

  globalImguiState->gpuCommandList.mutable_outputs_array.items    = globalImguiState->gpuMutableOutputsArray;
  globalImguiState->gpuCommandList.mutable_outputs_array.capacity = mutableOutputsArrayMaxCapacity;

  io->keyMap[IMGUI_KEY_TAB]       = GLFW_KEY_TAB;
  io->keyMap[IMGUI_KEY_LEFT]      = GLFW_KEY_LEFT;
  io->keyMap[IMGUI_KEY_RIGHT]     = GLFW_KEY_RIGHT;
  io->keyMap[IMGUI_KEY_UP]        = GLFW_KEY_UP;
  io->keyMap[IMGUI_KEY_DOWN]      = GLFW_KEY_DOWN;
  io->keyMap[IMGUI_KEY_PAGE_UP]   = GLFW_KEY_PAGE_UP;
  io->keyMap[IMGUI_KEY_PAGE_DOWN] = GLFW_KEY_PAGE_DOWN;
  io->keyMap[IMGUI_KEY_HOME]      = GLFW_KEY_HOME;
  io->keyMap[IMGUI_KEY_END]       = GLFW_KEY_END;
  io->keyMap[IMGUI_KEY_DELETE]    = GLFW_KEY_DELETE;
  io->keyMap[IMGUI_KEY_BACKSPACE] = GLFW_KEY_BACKSPACE;
  io->keyMap[IMGUI_KEY_ENTER]     = GLFW_KEY_ENTER;
  io->keyMap[IMGUI_KEY_ESCAPE]    = GLFW_KEY_ESCAPE;
  io->keyMap[IMGUI_KEY_A]         = GLFW_KEY_A;
  io->keyMap[IMGUI_KEY_C]         = GLFW_KEY_C;
  io->keyMap[IMGUI_KEY_V]         = GLFW_KEY_V;
  io->keyMap[IMGUI_KEY_X]         = GLFW_KEY_X;
  io->keyMap[IMGUI_KEY_Y]         = GLFW_KEY_Y;
  io->keyMap[IMGUI_KEY_Z]         = GLFW_KEY_Z;

  io->renderDrawLists  = imguiRenderDrawList;
  io->getClipboardText = imguiGLFW3ClipboardTextGet;
  io->setClipboardText = imguiGLFW3ClipboardTextSet;

  glfwSetMouseButtonCallback(window, imguiGLFW3MouseButtonCallback);
  glfwSetScrollCallback(window,      imguiGLFW3ScrollCallback);
  glfwSetKeyCallback(window,         imguiGLFW3KeyCallback);
  glfwSetCharCallback(window,        imguiGLFW3CharCallback);

  imguiCreateDeviceObjects();
}

void imguiSetProcessInputsState(ReiiBool32 enable) {
  globalImguiState->processInputs = enable;
}

static void imguiEasyTheming(ImVec3 colorText, ImVec3 colorHead, ImVec3 colorArea, ImVec3 colorBody, ImVec3 colorPops) {
  ImguiStyle * style = (ImguiStyle *)igGetStyle();

  style->colors[IMGUI_COLOR_TEXT]                       = REDGPU_32_STRUCT(ImVec4, colorText.x, colorText.y, colorText.z, 1.00f);
  style->colors[IMGUI_COLOR_TEXT_DISABLED]              = REDGPU_32_STRUCT(ImVec4, colorText.x, colorText.y, colorText.z, 0.58f);
  style->colors[IMGUI_COLOR_WINDOW_BACKGROUND]          = REDGPU_32_STRUCT(ImVec4, colorBody.x, colorBody.y, colorBody.z, 1.00f);
  style->colors[IMGUI_COLOR_CHILD_WINDOW_BACKGROUND]    = REDGPU_32_STRUCT(ImVec4, colorArea.x, colorArea.y, colorArea.z, 0.58f);
  style->colors[IMGUI_COLOR_BORDER]                     = REDGPU_32_STRUCT(ImVec4, colorBody.x, colorBody.y, colorBody.z, 0.00f);
  style->colors[IMGUI_COLOR_BORDER_SHADOW]              = REDGPU_32_STRUCT(ImVec4, colorBody.x, colorBody.y, colorBody.z, 0.00f);
  style->colors[IMGUI_COLOR_FRAME_BACKGROUND]           = REDGPU_32_STRUCT(ImVec4, colorArea.x, colorArea.y, colorArea.z, 1.00f);
  style->colors[IMGUI_COLOR_FRAME_BACKGROUND_HOVERED]   = REDGPU_32_STRUCT(ImVec4, colorHead.x, colorHead.y, colorHead.z, 0.78f);
  style->colors[IMGUI_COLOR_FRAME_BACKGROUND_ACTIVE]    = REDGPU_32_STRUCT(ImVec4, colorHead.x, colorHead.y, colorHead.z, 1.00f);
  style->colors[IMGUI_COLOR_TITLE_BACKGROUND]           = REDGPU_32_STRUCT(ImVec4, colorArea.x, colorArea.y, colorArea.z, 1.00f);
  style->colors[IMGUI_COLOR_TITLE_BACKGROUND_COLLAPSED] = REDGPU_32_STRUCT(ImVec4, colorArea.x, colorArea.y, colorArea.z, 0.75f);
  style->colors[IMGUI_COLOR_TITLE_BACKGROUND_ACTIVE]    = REDGPU_32_STRUCT(ImVec4, colorHead.x, colorHead.y, colorHead.z, 1.00f);
  style->colors[IMGUI_COLOR_MENU_BAR_BACKGROUND]        = REDGPU_32_STRUCT(ImVec4, colorArea.x, colorArea.y, colorArea.z, 1.00f);
  style->colors[IMGUI_COLOR_SCROLLBAR_BACKGROUND]       = REDGPU_32_STRUCT(ImVec4, colorArea.x, colorArea.y, colorArea.z, 1.00f);
  style->colors[IMGUI_COLOR_SCROLLBAR_GRAB]             = REDGPU_32_STRUCT(ImVec4, colorHead.x, colorHead.y, colorHead.z, 0.50f);
  style->colors[IMGUI_COLOR_SCROLLBAR_GRAB_HOVERED]     = REDGPU_32_STRUCT(ImVec4, colorHead.x, colorHead.y, colorHead.z, 0.78f);
  style->colors[IMGUI_COLOR_SCROLLBAR_GRAB_ACTIVE]      = REDGPU_32_STRUCT(ImVec4, colorHead.x, colorHead.y, colorHead.z, 1.00f);
  style->colors[IMGUI_COLOR_COMBO_BACKGROUND]           = REDGPU_32_STRUCT(ImVec4, colorArea.x, colorArea.y, colorArea.z, 1.00f);
  style->colors[IMGUI_COLOR_CHECK_MARK]                 = REDGPU_32_STRUCT(ImVec4, colorHead.x, colorHead.y, colorHead.z, 0.80f);
  style->colors[IMGUI_COLOR_SLIDER_GRAB]                = REDGPU_32_STRUCT(ImVec4, colorHead.x, colorHead.y, colorHead.z, 0.50f);
  style->colors[IMGUI_COLOR_SLIDER_GRAB_ACTIVE]         = REDGPU_32_STRUCT(ImVec4, colorHead.x, colorHead.y, colorHead.z, 1.00f);
  style->colors[IMGUI_COLOR_BUTTON]                     = REDGPU_32_STRUCT(ImVec4, colorHead.x, colorHead.y, colorHead.z, 0.50f);
  style->colors[IMGUI_COLOR_BUTTON_HOVERED]             = REDGPU_32_STRUCT(ImVec4, colorHead.x, colorHead.y, colorHead.z, 0.86f);
  style->colors[IMGUI_COLOR_BUTTON_ACTIVE]              = REDGPU_32_STRUCT(ImVec4, colorHead.x, colorHead.y, colorHead.z, 1.00f);
  style->colors[IMGUI_COLOR_HEADER]                     = REDGPU_32_STRUCT(ImVec4, colorHead.x, colorHead.y, colorHead.z, 0.76f);
  style->colors[IMGUI_COLOR_HEADER_HOVERED]             = REDGPU_32_STRUCT(ImVec4, colorHead.x, colorHead.y, colorHead.z, 0.86f);
  style->colors[IMGUI_COLOR_HEADER_ACTIVE]              = REDGPU_32_STRUCT(ImVec4, colorHead.x, colorHead.y, colorHead.z, 1.00f);
  style->colors[IMGUI_COLOR_COLUMN]                     = REDGPU_32_STRUCT(ImVec4, colorHead.x, colorHead.y, colorHead.z, 0.32f);
  style->colors[IMGUI_COLOR_COLUMN_HOVERED]             = REDGPU_32_STRUCT(ImVec4, colorHead.x, colorHead.y, colorHead.z, 0.78f);
  style->colors[IMGUI_COLOR_COLUMN_ACTIVE]              = REDGPU_32_STRUCT(ImVec4, colorHead.x, colorHead.y, colorHead.z, 1.00f);
  style->colors[IMGUI_COLOR_RESIZE_GRIP]                = REDGPU_32_STRUCT(ImVec4, colorHead.x, colorHead.y, colorHead.z, 0.15f);
  style->colors[IMGUI_COLOR_RESIZE_GRIP_HOVERED]        = REDGPU_32_STRUCT(ImVec4, colorHead.x, colorHead.y, colorHead.z, 0.78f);
  style->colors[IMGUI_COLOR_RESIZE_GRIP_ACTIVE]         = REDGPU_32_STRUCT(ImVec4, colorHead.x, colorHead.y, colorHead.z, 1.00f);
  style->colors[IMGUI_COLOR_CLOSE_BUTTON]               = REDGPU_32_STRUCT(ImVec4, colorText.x, colorText.y, colorText.z, 0.16f);
  style->colors[IMGUI_COLOR_CLOSE_BUTTON_HOVERED]       = REDGPU_32_STRUCT(ImVec4, colorText.x, colorText.y, colorText.z, 0.39f);
  style->colors[IMGUI_COLOR_CLOSE_BUTTON_ACTIVE]        = REDGPU_32_STRUCT(ImVec4, colorText.x, colorText.y, colorText.z, 1.00f);
  style->colors[IMGUI_COLOR_PLOT_LINES]                 = REDGPU_32_STRUCT(ImVec4, colorText.x, colorText.y, colorText.z, 0.63f);
  style->colors[IMGUI_COLOR_PLOT_LINES_HOVERED]         = REDGPU_32_STRUCT(ImVec4, colorHead.x, colorHead.y, colorHead.z, 1.00f);
  style->colors[IMGUI_COLOR_PLOT_HISTOGRAM]             = REDGPU_32_STRUCT(ImVec4, colorText.x, colorText.y, colorText.z, 0.63f);
  style->colors[IMGUI_COLOR_PLOT_HISTOGRAM_HOVERED]     = REDGPU_32_STRUCT(ImVec4, colorHead.x, colorHead.y, colorHead.z, 1.00f);
  style->colors[IMGUI_COLOR_TEXT_SELECTED_BACKGROUND]   = REDGPU_32_STRUCT(ImVec4, colorHead.x, colorHead.y, colorHead.z, 0.43f);
  style->colors[IMGUI_COLOR_POPUP_BACKGROUND]           = REDGPU_32_STRUCT(ImVec4, colorPops.x, colorPops.y, colorPops.z, 0.92f);
  style->colors[IMGUI_COLOR_MODAL_WINDOW_DARKENING]     = REDGPU_32_STRUCT(ImVec4, colorArea.x, colorArea.y, colorArea.z, 0.73f);
}

static void imguiThemeGammaCorrectColors() {
  ImguiStyle * style = (ImguiStyle *)igGetStyle();

  for (int i = 0; i < IMGUI_COLOR_COUNT; i += 1) {
    style->colors[i].x *= style->colors[i].x;
    style->colors[i].y *= style->colors[i].y;
    style->colors[i].z *= style->colors[i].z;
  }
}
