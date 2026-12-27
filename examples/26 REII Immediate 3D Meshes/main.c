#if 0
set -x
rm *.o

gcc $@ main.c ../../vkfast.c "../../extra/vkFast Extensions/REII/vkfast_ext_reii.c" /home/linuxbrew/RedGpuSDK/redgpu.c /home/linuxbrew/RedGpuSDK/redgpu_2.c /home/linuxbrew/RedGpuSDK/redgpu_32.c -I/home/linuxbrew/.linuxbrew/include/ -I/home/linuxbrew/.linuxbrew/Cellar/xorgproto/2025.1/include/ -I/var/home/linuxbrew/.linuxbrew/Cellar/libxcb/1.17.0/include/ /home/linuxbrew/.linuxbrew/Cellar/glfw/3.5.1/lib/libglfw3.a /home/linuxbrew/.linuxbrew/lib/libX11.so /home/linuxbrew/.linuxbrew/lib/libvulkan.so -lm

exit
#endif

#include "../../vkfast.h"
#include "../../extra/vkFast Extensions/REII/vkfast_ext_reii.h"
#include "../../extra/vkFast Extensions/ReBAR/vkfast_ext_rebar.h"
#include "../../extra/ct_universal_stack/ct_universal_stack.h"
#define PAR_SHAPES_IMPLEMENTATION
#include "../../extra/par_shapes/par_shapes.h"
#define VKFAST_EXAMPLES_COMMON_INCLUDE_GLFW3
#include "../Common/vkfast_examples_common.h"

int main() {
#if defined(__MINGW32__)
  SetProcessDPIAware();
#elif defined(_WIN32)
  SetProcessDpiAwareness(PROCESS_PER_MONITOR_DPI_AWARE);
#endif

#if defined(_MSC_VER) && defined(_DEBUG)
  _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif

  int window_w = 700;
  int window_h = 700;

  glfwInit();
  glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
  GLFWwindow * window = glfwCreateWindow(window_w, window_h, "[vkFast] REII Immediate 3D Meshes", 0, 0);
#if defined(_WIN32)
  void * window_handle = (void *)glfwGetWin32Window(window);
#elif defined(__linux__) && !defined(__ANDROID__)
  // NOTE(Constantine): this struct's layout is defined in redgpu_32.c file of REDGPU 2 SDK.
  struct X11WindowData {
    Display * display;
    Window    window;
    Atom      wmDeleteMessage;
  };
  struct X11WindowData windowData = {0};
  windowData.display = glfwGetX11Display();
  windowData.window = glfwGetX11Window(window);
  windowData.wmDeleteMessage = 0;
  REDGPU_2_EXPECTFL(windowData.display != NULL || !"On Wayland, you need to run the app like this: XDG_SESSION_TYPE=x11 ./a.out");
  REDGPU_2_EXPECTFL(windowData.window  != 0    || !"On Wayland, you need to run the app like this: XDG_SESSION_TYPE=x11 ./a.out");
  void * window_handle = &windowData;
#endif

  // NOTE(Constantine): You can also define REDGPU_COMPILE_SWITCH_DEBUG to see extra errors.
  gpu_handle_context_t ctx = vfContextInit(1, NULL, FF, LL);
  vfWindowFullscreen(ctx, window_handle, "[vkFast] REII Immediate 3D Meshes", window_w, window_h, 0, RED_PRESENT_VSYNC_MODE_ON, FF, LL);

  const int EXAMPLE_REQUIRED_GPU_STRUCT_MEMBER_BINDING_ALIGNMENT = 4;

  {
    vf_handle_context_t * context = (vf_handle_context_t *)ctx;
    REDGPU_2_EXPECTFL(context->gpuInfo->minArrayRORWStructMemberRangeBytesAlignment == EXAMPLE_REQUIRED_GPU_STRUCT_MEMBER_BINDING_ALIGNMENT || !"This example app requires a certain GPU struct member binding alignment for reiiCommandBindStorageRaw() calls to work as expected.");
  }

  const unsigned array65536[2] = {65536, 65536};

  gpu_thread_t gpu_thread = NULL;
  vfGpuThreadCreate(ctx, 1, &gpu_thread, NULL, FF, LL);

  VfeReBARMallocShared vertexDataHandles = {0};
  volatile ReiiVec4 * vertexData = (volatile ReiiVec4 *)vfeReBARMallocSharedFL(ctx, 245040 * 2, &vertexDataHandles, FF, LL);

  CtUniStack vertexDataStack = {0};
  vertexDataStack.base          = (void *)vertexData;
  vertexDataStack.bytesCountMax = vertexDataHandles.bytesCount;

  CtUniStack pos_stack = {0};
  CtUniStack col_stack = {0};
  ctUniStackViewAndAdvanceFL(&vertexDataStack, 245040, &pos_stack, FF, LL);
  ctUniStackViewAndAdvanceFL(&vertexDataStack, 245040, &col_stack, FF, LL);

  RedStructMemberArray posStorageRaw = {0};
  RedStructMemberArray colStorageRaw = {0};
  vfeReBARGetStorageRawFL(ctx, &vertexDataHandles, pos_stack.base, pos_stack.bytesCountTaken, &posStorageRaw, FF, LL);
  vfeReBARGetStorageRawFL(ctx, &vertexDataHandles, col_stack.base, col_stack.bytesCountTaken, &colStorageRaw, FF, LL);

  {
    REDGPU_2_EXPECTFL((posStorageRaw.arrayRangeBytesFirst % EXAMPLE_REQUIRED_GPU_STRUCT_MEMBER_BINDING_ALIGNMENT) == 0);
    REDGPU_2_EXPECTFL((colStorageRaw.arrayRangeBytesFirst % EXAMPLE_REQUIRED_GPU_STRUCT_MEMBER_BINDING_ALIGNMENT) == 0);
  }

  #include "mesh.vs.h"
  #include "mesh.fs.h"
  gpu_program_info_t vp = {0};
  vp.program_binary_bytes_count = sizeof(g_main_vs);
  vp.program_binary             = g_main_vs;
  gpu_program_info_t fp = {0};
  fp.program_binary_bytes_count = sizeof(g_main_fs);
  fp.program_binary             = g_main_fs;
  char * vp_string = NULL;
  char * fp_string = NULL;

  ReiiMeshState mesh_state                                  = {0};
  mesh_state.rasterizationDepthClampEnable                  = 0;
  mesh_state.rasterizationCullMode                          = REII_CULL_MODE_NONE;
  mesh_state.rasterizationFrontFace                         = REII_FRONT_FACE_COUNTER_CLOCKWISE;
  mesh_state.rasterizationDepthBiasEnable                   = 0;
  mesh_state.rasterizationDepthBiasConstantFactor           = 0;
  mesh_state.rasterizationDepthBiasSlopeFactor              = 0;
  mesh_state.multisampleEnable                              = 1;
  mesh_state.multisampleAlphaToCoverageEnable               = 0;
  mesh_state.multisampleAlphaToOneEnable                    = 0;
  mesh_state.depthTestEnable                                = 1;
  mesh_state.depthTestDepthWriteEnable                      = 1;
  mesh_state.depthTestDepthCompareOp                        = REII_COMPARE_OP_GREATER_OR_EQUAL;
  mesh_state.stencilTestEnable                              = 0;
  mesh_state.stencilTestFrontStencilTestFailOp              = REII_STENCIL_OP_KEEP;
  mesh_state.stencilTestFrontStencilTestPassDepthTestPassOp = REII_STENCIL_OP_KEEP;
  mesh_state.stencilTestFrontStencilTestPassDepthTestFailOp = REII_STENCIL_OP_KEEP;
  mesh_state.stencilTestFrontCompareOp                      = REII_COMPARE_OP_NEVER;
  mesh_state.stencilTestBackStencilTestFailOp               = REII_STENCIL_OP_KEEP;
  mesh_state.stencilTestBackStencilTestPassDepthTestPassOp  = REII_STENCIL_OP_KEEP;
  mesh_state.stencilTestBackStencilTestPassDepthTestFailOp  = REII_STENCIL_OP_KEEP;
  mesh_state.stencilTestBackCompareOp                       = REII_COMPARE_OP_NEVER;
  mesh_state.stencilTestFrontAndBackCompareMask             = 0;
  mesh_state.stencilTestFrontAndBackWriteMask               = 0;
  mesh_state.stencilTestFrontAndBackReference               = 0;
  mesh_state.blendLogicOpEnable                             = 0;
  mesh_state.blendLogicOp                                   = REII_LOGIC_OP_CLEAR;
  mesh_state.blendConstants[0]                              = 0;
  mesh_state.blendConstants[1]                              = 0;
  mesh_state.blendConstants[2]                              = 0;
  mesh_state.blendConstants[3]                              = 0;
  mesh_state.outputColorWriteEnableR                        = 1;
  mesh_state.outputColorWriteEnableG                        = 1;
  mesh_state.outputColorWriteEnableB                        = 1;
  mesh_state.outputColorWriteEnableA                        = 1;
  mesh_state.outputColorBlendEnable                         = 0;
  mesh_state.outputColorBlendColorFactorSource              = REII_BLEND_FACTOR_ZERO;
  mesh_state.outputColorBlendColorFactorTarget              = REII_BLEND_FACTOR_ZERO;
  mesh_state.outputColorBlendColorOp                        = REII_BLEND_OP_ADD;
  mesh_state.outputColorBlendAlphaFactorSource              = REII_BLEND_FACTOR_ZERO;
  mesh_state.outputColorBlendAlphaFactorTarget              = REII_BLEND_FACTOR_ZERO;
  mesh_state.outputColorBlendAlphaOp                        = REII_BLEND_OP_ADD;
  mesh_state.codeVertex                                     = vp_string;
  mesh_state.codeFragment                                   = fp_string;
  mesh_state.extension                                      = NULL;
  mesh_state.programVertex                                  = vp;
  mesh_state.programFragment                                = fp;
  mesh_state.compileInfo.state_multisample_count            = RED_MULTISAMPLE_COUNT_BITFLAG_4;
  mesh_state.compileInfo.output_depth_stencil_enable        = 1;
  mesh_state.compileInfo.output_depth_stencil_format        = RED_FORMAT_DEPTH_32_FLOAT;
  mesh_state.compileInfo.output_color_format                = RED_FORMAT_RGBA_8_8_8_8_UINT_TO_FLOAT_0_1_GAMMA_CORRECTED;

  RedStructDeclarationMember slots[2] = {0};
  slots[0].slot            = 0;
  slots[0].type            = RED_STRUCT_MEMBER_TYPE_ARRAY_RO_RW;
  slots[0].count           = 1;
  slots[0].visibleToStages = RED_VISIBLE_TO_STAGE_BITFLAG_VERTEX;
  slots[1].slot            = 1;
  slots[1].type            = RED_STRUCT_MEMBER_TYPE_ARRAY_RO_RW;
  slots[1].count           = 1;
  slots[1].visibleToStages = RED_VISIBLE_TO_STAGE_BITFLAG_VERTEX;

  mesh_state.programPipelineInfo.variables_slot        = 2;
  mesh_state.programPipelineInfo.variables_bytes_count = 2 * sizeof(ReiiVec4);
  mesh_state.programPipelineInfo.struct_members_count  = countof(slots);
  mesh_state.programPipelineInfo.struct_members        = slots;
  mesh_state.programPipelineInfoSamplersCount          = 0;

  reiiMeshStateCompile(ctx, &mesh_state);

  ReiiHandleTextureMemory outputDSTexMemory = {0};
  reiiCreateTextureMemory(ctx, GPU_EXTRA_REII_TEXTURE_TYPE_OUTPUT_DEPTH_STENCIL_MSAA, (288/*mb*/ * 1024 * 1024), &outputDSTexMemory);
  ReiiHandleTexture houtputdstex = {0};
  ReiiHandleTexture * outputdstex = &houtputdstex;
  reiiCreateTextureFromTextureMemory(ctx, &outputDSTexMemory, REII_TEXTURE_BINDING_2D, &houtputdstex);
  reiiTextureSetStateMsaa(ctx, REII_TEXTURE_BINDING_2D, outputdstex, 4);
  reiiTextureSetStateMipmap(ctx, REII_TEXTURE_BINDING_2D, outputdstex, 0);
  reiiTextureSetStateMipmapLevelsCount(ctx, REII_TEXTURE_BINDING_2D, outputdstex, 1);
  reiiTextureDefineAndCopyFromCpu(ctx, REII_TEXTURE_BINDING_2D, outputdstex, 0, REII_TEXTURE_TEXEL_FORMAT_DS, window_w, window_h, REII_TEXTURE_TEXEL_FORMAT_DS, REII_TEXTURE_TEXEL_TYPE_FLOAT, 4, NULL, 1, &gpu_thread, array65536, FF, LL);

  ReiiHandleTextureMemory outputTexMemory = {0};
  reiiCreateTextureMemory(ctx, GPU_EXTRA_REII_TEXTURE_TYPE_OUTPUT_COLOR, (288/*mb*/ * 1024 * 1024), &outputTexMemory);
  ReiiHandleTexture houtputtex = {0};
  ReiiHandleTexture * outputtex = &houtputtex;
  reiiCreateTextureFromTextureMemory(ctx, &outputTexMemory, REII_TEXTURE_BINDING_2D, &houtputtex);
  reiiTextureSetStateMipmap(ctx, REII_TEXTURE_BINDING_2D, outputtex, 0);
  reiiTextureSetStateMipmapLevelsCount(ctx, REII_TEXTURE_BINDING_2D, outputtex, 1);
  reiiTextureDefineAndCopyFromCpu(ctx, REII_TEXTURE_BINDING_2D, outputtex, 0, REII_TEXTURE_TEXEL_FORMAT_RGBA_GAMMA_CORRECTED, window_w, window_h, REII_TEXTURE_TEXEL_FORMAT_RGBA_GAMMA_CORRECTED, REII_TEXTURE_TEXEL_TYPE_U8, 4, NULL, 1, &gpu_thread, array65536, FF, LL);

  ReiiHandleTextureMemory outputMSTexMemory = {0};
  reiiCreateTextureMemory(ctx, GPU_EXTRA_REII_TEXTURE_TYPE_OUTPUT_COLOR_MSAA, (288/*mb*/ * 1024 * 1024), &outputMSTexMemory);
  ReiiHandleTexture houtputmstex = {0};
  ReiiHandleTexture * outputmstex = &houtputmstex;
  reiiCreateTextureFromTextureMemory(ctx, &outputMSTexMemory, REII_TEXTURE_BINDING_2D, &houtputmstex);
  reiiTextureSetStateMsaa(ctx, REII_TEXTURE_BINDING_2D, outputmstex, 4);
  reiiTextureSetStateMipmap(ctx, REII_TEXTURE_BINDING_2D, outputmstex, 0);
  reiiTextureSetStateMipmapLevelsCount(ctx, REII_TEXTURE_BINDING_2D, outputmstex, 1);
  reiiTextureDefineAndCopyFromCpu(ctx, REII_TEXTURE_BINDING_2D, outputmstex, 0, REII_TEXTURE_TEXEL_FORMAT_RGBA_GAMMA_CORRECTED, window_w, window_h, REII_TEXTURE_TEXEL_FORMAT_RGBA_GAMMA_CORRECTED, REII_TEXTURE_TEXEL_TYPE_U8, 4, NULL, 1, &gpu_thread, array65536, FF, LL);

  float mesh_vertices[] = {
    #include "../../extra/3D Mesh Suzanne Head/3d_mesh_vertices_suzanne_head.h"
  };

  par_shapes_mesh * sphere = par_shapes_create_subdivided_sphere(3);
  REDGPU_2_EXPECTFL(sphere != NULL);

  par_shapes_mesh * cube = par_shapes_create_cube();
  par_shapes_rotate(cube, PAR_PI / 5.0, (float[]){0, 1, 0});

  par_shapes_mesh * dodecahedron = par_shapes_create_dodecahedron();
  par_shapes_unweld(dodecahedron, true);
  par_shapes_compute_normals(dodecahedron);

  // A par scene:

  // Tessellate an open-ended cylinder with 30 slices and 3 stacks.
  par_shapes_mesh * open_cylinder = par_shapes_create_cylinder(30, 3);
  par_shapes_rotate(open_cylinder, -PAR_PI / 2.0, (float[]) {1, 0, 0});
  par_shapes_translate(open_cylinder, 0, 0, 3);

  // Create a disk-shaped cylinder cap with 30 slices.
  par_shapes_mesh * disk_cylinder = par_shapes_create_disk(1, 30, (float[]){0, 1, 3}, (float[]){0, 1, 0});

  // Instantiate a dome shape.
  par_shapes_mesh * dome = par_shapes_create_hemisphere(10, 10);
  par_shapes_scale(dome, 0.2, 0.2, 0.2);
  par_shapes_translate(dome, 0, 1, 3);

  // Create a rectangular backdrop.
  par_shapes_mesh * rect = par_shapes_create_plane(3, 3);
  par_shapes_translate(rect, -0.5, 0, 1);
  par_shapes_scale(rect, 4, 1.5, 1);

  // Place a submerged donut into the scene.
  par_shapes_mesh * donut = par_shapes_create_torus(30, 40, 0.1);
  par_shapes_scale(donut, 2, 2, 2);
  par_shapes_translate(donut, 0, 0, 3);

  uint64_t batch = 0;
  ReiiHandleCommandList hlist = {0};
  ReiiHandleCommandList * list = &hlist;
  Red2Output mutable_outputs_array[3]  = {0};
  list->mutable_outputs_array.items    = mutable_outputs_array;
  list->mutable_outputs_array.capacity = countof(mutable_outputs_array);

  ReiiVec4   camera_pos  = {0, 0, -2.f};
  ReiiVec4   camera_quat = {0, 0, 0, 1};
  ReiiBool32 camera_is_enabled = 1;
  if (camera_is_enabled == 1) {
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
  }

  glfwPollEvents();
  double mouse_x = 0;
  double mouse_y = 0;
  glfwGetCursorPos(window, &mouse_x, &mouse_y);
  double mouse_x_prev = mouse_x;
  double mouse_y_prev = mouse_y;
  int    mouse_right_mouse_button_state_prev = 0;

  int previous_window_w = window_w;
  int previous_window_h = window_h;

  while (glfwWindowShouldClose(window) == 0) {
    glfwPollEvents();
  
    int os_window_w = 0;
    int os_window_h = 0;
    glfwGetWindowSize(window, &os_window_w, &os_window_h);

    if (vfWindowIsMinimized(ctx) || os_window_w == 0 || os_window_h == 0) {
      continue;
    }

    {
      vfWindowGetSize(ctx, &window_w, &window_h);

      if (window_w != previous_window_w || window_h != previous_window_h) {
        // Recreate output textures then.

        vfAllQueuesWaitIdle(ctx, FF, LL);

        vfGpuThreadDestroy(ctx, gpu_thread);
        gpu_thread = NULL;
        vfGpuThreadCreate(ctx, 1, &gpu_thread, NULL, FF, LL);

        reiiDestroyEx(ctx, GPU_EXTRA_REII_DESTROY_TYPE_TEXTURE, outputmstex);
        reiiDestroyEx(ctx, GPU_EXTRA_REII_DESTROY_TYPE_TEXTURE, outputtex);
        reiiDestroyEx(ctx, GPU_EXTRA_REII_DESTROY_TYPE_TEXTURE, outputdstex);

        reiiResetTextureMemory(ctx, &outputMSTexMemory);
        reiiResetTextureMemory(ctx, &outputTexMemory);
        reiiResetTextureMemory(ctx, &outputDSTexMemory);

        reiiCreateTextureFromTextureMemory(ctx, &outputDSTexMemory, REII_TEXTURE_BINDING_2D, &houtputdstex);
        reiiTextureSetStateMsaa(ctx, REII_TEXTURE_BINDING_2D, outputdstex, 4);
        reiiTextureSetStateMipmap(ctx, REII_TEXTURE_BINDING_2D, outputdstex, 0);
        reiiTextureSetStateMipmapLevelsCount(ctx, REII_TEXTURE_BINDING_2D, outputdstex, 1);
        reiiTextureDefineAndCopyFromCpu(ctx, REII_TEXTURE_BINDING_2D, outputdstex, 0, REII_TEXTURE_TEXEL_FORMAT_DS, window_w, window_h, REII_TEXTURE_TEXEL_FORMAT_DS, REII_TEXTURE_TEXEL_TYPE_FLOAT, 4, NULL, 1, &gpu_thread, array65536, FF, LL);

        reiiCreateTextureFromTextureMemory(ctx, &outputTexMemory, REII_TEXTURE_BINDING_2D, &houtputtex);
        reiiTextureSetStateMipmap(ctx, REII_TEXTURE_BINDING_2D, outputtex, 0);
        reiiTextureSetStateMipmapLevelsCount(ctx, REII_TEXTURE_BINDING_2D, outputtex, 1);
        reiiTextureDefineAndCopyFromCpu(ctx, REII_TEXTURE_BINDING_2D, outputtex, 0, REII_TEXTURE_TEXEL_FORMAT_RGBA_GAMMA_CORRECTED, window_w, window_h, REII_TEXTURE_TEXEL_FORMAT_RGBA_GAMMA_CORRECTED, REII_TEXTURE_TEXEL_TYPE_U8, 4, NULL, 1, &gpu_thread, array65536, FF, LL);

        reiiCreateTextureFromTextureMemory(ctx, &outputMSTexMemory, REII_TEXTURE_BINDING_2D, &houtputmstex);
        reiiTextureSetStateMsaa(ctx, REII_TEXTURE_BINDING_2D, outputmstex, 4);
        reiiTextureSetStateMipmap(ctx, REII_TEXTURE_BINDING_2D, outputmstex, 0);
        reiiTextureSetStateMipmapLevelsCount(ctx, REII_TEXTURE_BINDING_2D, outputmstex, 1);
        reiiTextureDefineAndCopyFromCpu(ctx, REII_TEXTURE_BINDING_2D, outputmstex, 0, REII_TEXTURE_TEXEL_FORMAT_RGBA_GAMMA_CORRECTED, window_w, window_h, REII_TEXTURE_TEXEL_FORMAT_RGBA_GAMMA_CORRECTED, REII_TEXTURE_TEXEL_TYPE_U8, 4, NULL, 1, &gpu_thread, array65536, FF, LL);
      }

      previous_window_w = window_w;
      previous_window_h = window_h;
    }

    glfwGetCursorPos(window, &mouse_x, &mouse_y);

    int mouse_right_mouse_button_state = glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_2);

    // NOTE(Constantine):
    // Camera quaternion rotation and translation.
    const float mouse_move_sensitivity = 0.0035f;
    const float camera_move_speed      = 0.1f;
    if (mouse_right_mouse_button_state == GLFW_PRESS && mouse_right_mouse_button_state != mouse_right_mouse_button_state_prev) {
      camera_is_enabled = !camera_is_enabled;
      glfwSetInputMode(window, GLFW_CURSOR, camera_is_enabled == 1 ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);
    } else if (camera_is_enabled == 1) {
      float mouse_move_x = (float)(mouse_x - mouse_x_prev) * mouse_move_sensitivity;
      float mouse_move_y = (float)(mouse_y - mouse_y_prev) * mouse_move_sensitivity;

      float key_f = glfwGetKey(window, GLFW_KEY_W);
      float key_b = glfwGetKey(window, GLFW_KEY_S);

      float key_r = glfwGetKey(window, GLFW_KEY_D);
      float key_l = glfwGetKey(window, GLFW_KEY_A);

      float key_u = glfwGetKey(window, GLFW_KEY_E);
      float key_d = glfwGetKey(window, GLFW_KEY_Q);

      float rot_x[4];
      float rot_y[4];
  
      float axis_x[3] = {1, 0, 0};
      float axis_y[3] = {0, 1, 0};
      quatFromAxisAngle(rot_y, axis_y, mouse_move_x);
      quatFromAxisAngle(rot_x, axis_x, mouse_move_y);
  
      quatMul(&camera_quat.x, &camera_quat.x, rot_x);
      quatMul(&camera_quat.x, rot_y, &camera_quat.x);

      float side_vec[3] = {1, 0, 0};
      float   up_vec[3] = {0, 1, 0};
      float  dir_vec[3] = {0, 0, 1};
      quatRotateVec3Fast(side_vec, side_vec, &camera_quat.x);
      quatRotateVec3Fast(  up_vec,   up_vec, &camera_quat.x);
      quatRotateVec3Fast( dir_vec,  dir_vec, &camera_quat.x);

      vec3Mulf(side_vec, side_vec, key_r - key_l);
      vec3Mulf(  up_vec,   up_vec, key_u - key_d);
      vec3Mulf( dir_vec,  dir_vec, key_f - key_b);
  
      float move_vec_normalized[3] = {0, 0, 0};

      vec3Add(move_vec_normalized, move_vec_normalized, side_vec);
      vec3Add(move_vec_normalized, move_vec_normalized,   up_vec);
      vec3Add(move_vec_normalized, move_vec_normalized,  dir_vec);

      float move_vec_len = sqrtf(
        move_vec_normalized[0] * move_vec_normalized[0] +
        move_vec_normalized[1] * move_vec_normalized[1] +
        move_vec_normalized[2] * move_vec_normalized[2]
      );
      if (move_vec_len != 0) {
        move_vec_normalized[0] /= move_vec_len;
        move_vec_normalized[1] /= move_vec_len;
        move_vec_normalized[2] /= move_vec_len;
      }

      vec3Mulf(move_vec_normalized, move_vec_normalized, camera_move_speed);

      vec3Add(&camera_pos.x, &camera_pos.x, move_vec_normalized);
    }

    gpu_batch_info_t bindings_info = {0};
    bindings_info.max_new_bindings_sets_count = 2;
    bindings_info.max_storage_binds_count     = 2;
    bindings_info.max_texture_rw_binds_count  = 1;
    batch = vfBatchBegin(ctx, batch, &bindings_info, NULL, FF, LL);
    list->batch_id = batch;
    reiiCommandListReset(ctx, list);
    reiiCommandSetViewportEx(ctx, list, 0, 0, window_w, window_h, 0, 1);
    reiiCommandSetScissor(ctx, list, 0, 0, window_w, window_h);
    ReiiVec4 clearC = (ReiiVec4){0.f, 0.f, 0.25f, 1.f};
    clearC.r *= clearC.r;
    clearC.g *= clearC.g;
    clearC.b *= clearC.b;
    //clearC.a *= clearC.a; // Do not gamma correct alpha
    reiiCommandClearTexture(ctx, list, outputdstex, outputmstex, outputmstex->texture, REII_CLEAR_DEPTH_BIT | REII_CLEAR_COLOR_BIT, 0.f, 0, clearC.b, clearC.g, clearC.r, clearC.a);
    reiiCommandMeshSetState(ctx, list, &mesh_state, NULL);
    reiiCommandBindNewBindingsSet(ctx, list, countof(slots), slots);
    reiiCommandBindStorageRaw(ctx, list, 0, 1, &posStorageRaw);
    reiiCommandBindStorageRaw(ctx, list, 1, 1, &colStorageRaw);
    reiiCommandBindNewBindingsEnd(ctx, list);
    reiiCommandBindVariablesCopy(ctx, list, 0 * sizeof(ReiiVec4), 1 * sizeof(ReiiVec4), &camera_pos);
    reiiCommandBindVariablesCopy(ctx, list, 1 * sizeof(ReiiVec4), 1 * sizeof(ReiiVec4), &camera_quat);
    // Draw colored triangle
    {
      ReiiVec4 * col1 = ctUniStackPushFL(&col_stack, sizeof(ReiiVec4), FF, LL);
      ReiiVec4 * col2 = ctUniStackPushFL(&col_stack, sizeof(ReiiVec4), FF, LL);
      ReiiVec4 * col3 = ctUniStackPushFL(&col_stack, sizeof(ReiiVec4), FF, LL);
      ReiiVec4 * pos1 = ctUniStackPushFL(&pos_stack, sizeof(ReiiVec4), FF, LL);
      ReiiVec4 * pos2 = ctUniStackPushFL(&pos_stack, sizeof(ReiiVec4), FF, LL);
      ReiiVec4 * pos3 = ctUniStackPushFL(&pos_stack, sizeof(ReiiVec4), FF, LL);

      col1[0] = (ReiiVec4){1, 0, 0, 1};
      pos1[0] = (ReiiVec4){1, 1, 0, 1};
      col2[0] = (ReiiVec4){0, 1, 0, 1};
      pos2[0] = (ReiiVec4){0, 2, 0, 1};
      col3[0] = (ReiiVec4){0, 0, 1, 1};
      pos3[0] = (ReiiVec4){0, 1, 1, 1};
    }
    // Draw suzanne head
    for (int i = 0, mesh_vertices_count = countof(mesh_vertices) / 3; i < mesh_vertices_count; i += 1) {
      ReiiVec4 * col = ctUniStackPushFL(&col_stack, sizeof(ReiiVec4), FF, LL);
      ReiiVec4 * pos = ctUniStackPushFL(&pos_stack, sizeof(ReiiVec4), FF, LL);

      float scale = 0.5f;
      col[0] = (ReiiVec4){i * 0.00025f, 0, 0.1f, 1};
      pos->x = mesh_vertices[i * 3 + 0] * scale;
      pos->y = mesh_vertices[i * 3 + 1] * scale;
      pos->z = mesh_vertices[i * 3 + 2] * scale;
      pos->w = 1;
    }
    // Draw sphere
    {
      const par_shapes_mesh * par_mesh = sphere;

      float scale = 1.f;
      float offset_x = 3.f;
      float offset_y = 0.f;
      float offset_z = 0.f;

      for (int i = 0; i < par_mesh->ntriangles; i += 1) {
        const uint64_t tri_vert2_idx = par_mesh->triangles[i * 3 + 0];
        const uint64_t tri_vert1_idx = par_mesh->triangles[i * 3 + 1];
        const uint64_t tri_vert0_idx = par_mesh->triangles[i * 3 + 2];

        ReiiVec4 * col1 = ctUniStackPushFL(&col_stack, sizeof(ReiiVec4), FF, LL);
        ReiiVec4 * col2 = ctUniStackPushFL(&col_stack, sizeof(ReiiVec4), FF, LL);
        ReiiVec4 * col3 = ctUniStackPushFL(&col_stack, sizeof(ReiiVec4), FF, LL);
        ReiiVec4 * pos1 = ctUniStackPushFL(&pos_stack, sizeof(ReiiVec4), FF, LL);
        ReiiVec4 * pos2 = ctUniStackPushFL(&pos_stack, sizeof(ReiiVec4), FF, LL);
        ReiiVec4 * pos3 = ctUniStackPushFL(&pos_stack, sizeof(ReiiVec4), FF, LL);

        col1[0] = (ReiiVec4){i * 0.00025f, 0, 0.1f, 1};
        pos1->x = par_mesh->points[tri_vert0_idx * 3 + 0] * scale + offset_x;
        pos1->y = par_mesh->points[tri_vert0_idx * 3 + 1] * scale + offset_y;
        pos1->z = par_mesh->points[tri_vert0_idx * 3 + 2] * scale + offset_z;
        pos1->w = 1;

        col2[0] = (ReiiVec4){i * 0.00025f, 0, 0.1f, 1};
        pos2->x = par_mesh->points[tri_vert1_idx * 3 + 0] * scale + offset_x;
        pos2->y = par_mesh->points[tri_vert1_idx * 3 + 1] * scale + offset_y;
        pos2->z = par_mesh->points[tri_vert1_idx * 3 + 2] * scale + offset_z;
        pos2->w = 1;

        col3[0] = (ReiiVec4){i * 0.00025f, 0, 0.1f, 1};
        pos3->x = par_mesh->points[tri_vert2_idx * 3 + 0] * scale + offset_x;
        pos3->y = par_mesh->points[tri_vert2_idx * 3 + 1] * scale + offset_y;
        pos3->z = par_mesh->points[tri_vert2_idx * 3 + 2] * scale + offset_z;
        pos3->w = 1;
      }
    }
    // Draw rotated cube
    {
      const par_shapes_mesh * par_mesh = cube;

      float scale = 1.f;
      float offset_x = -3.f;
      float offset_y = 0.f;
      float offset_z = 0.f;

      for (int i = 0; i < par_mesh->ntriangles; i += 1) {
        const uint64_t tri_vert2_idx = par_mesh->triangles[i * 3 + 0];
        const uint64_t tri_vert1_idx = par_mesh->triangles[i * 3 + 1];
        const uint64_t tri_vert0_idx = par_mesh->triangles[i * 3 + 2];

        ReiiVec4 * col1 = ctUniStackPushFL(&col_stack, sizeof(ReiiVec4), FF, LL);
        ReiiVec4 * col2 = ctUniStackPushFL(&col_stack, sizeof(ReiiVec4), FF, LL);
        ReiiVec4 * col3 = ctUniStackPushFL(&col_stack, sizeof(ReiiVec4), FF, LL);
        ReiiVec4 * pos1 = ctUniStackPushFL(&pos_stack, sizeof(ReiiVec4), FF, LL);
        ReiiVec4 * pos2 = ctUniStackPushFL(&pos_stack, sizeof(ReiiVec4), FF, LL);
        ReiiVec4 * pos3 = ctUniStackPushFL(&pos_stack, sizeof(ReiiVec4), FF, LL);

        col1[0] = (ReiiVec4){i * 0.0025f, 0, 0.1f, 1};
        pos1->x = par_mesh->points[tri_vert0_idx * 3 + 0] * scale + offset_x;
        pos1->y = par_mesh->points[tri_vert0_idx * 3 + 1] * scale + offset_y;
        pos1->z = par_mesh->points[tri_vert0_idx * 3 + 2] * scale + offset_z;
        pos1->w = 1;

        col2[0] = (ReiiVec4){i * 0.0025f, 0, 0.1f, 1};
        pos2->x = par_mesh->points[tri_vert1_idx * 3 + 0] * scale + offset_x;
        pos2->y = par_mesh->points[tri_vert1_idx * 3 + 1] * scale + offset_y;
        pos2->z = par_mesh->points[tri_vert1_idx * 3 + 2] * scale + offset_z;
        pos2->w = 1;

        col3[0] = (ReiiVec4){i * 0.0025f, 0, 0.1f, 1};
        pos3->x = par_mesh->points[tri_vert2_idx * 3 + 0] * scale + offset_x;
        pos3->y = par_mesh->points[tri_vert2_idx * 3 + 1] * scale + offset_y;
        pos3->z = par_mesh->points[tri_vert2_idx * 3 + 2] * scale + offset_z;
        pos3->w = 1;
      }
    }
    // Draw dodecahedron
    {
      const par_shapes_mesh * par_mesh = dodecahedron;

      float scale = 1.f;
      float offset_x = -6.f;
      float offset_y = 0.f;
      float offset_z = 0.f;

      for (int i = 0; i < par_mesh->ntriangles; i += 1) {
        const uint64_t tri_vert2_idx = par_mesh->triangles[i * 3 + 0];
        const uint64_t tri_vert1_idx = par_mesh->triangles[i * 3 + 1];
        const uint64_t tri_vert0_idx = par_mesh->triangles[i * 3 + 2];

        ReiiVec4 * col1 = ctUniStackPushFL(&col_stack, sizeof(ReiiVec4), FF, LL);
        ReiiVec4 * col2 = ctUniStackPushFL(&col_stack, sizeof(ReiiVec4), FF, LL);
        ReiiVec4 * col3 = ctUniStackPushFL(&col_stack, sizeof(ReiiVec4), FF, LL);
        ReiiVec4 * pos1 = ctUniStackPushFL(&pos_stack, sizeof(ReiiVec4), FF, LL);
        ReiiVec4 * pos2 = ctUniStackPushFL(&pos_stack, sizeof(ReiiVec4), FF, LL);
        ReiiVec4 * pos3 = ctUniStackPushFL(&pos_stack, sizeof(ReiiVec4), FF, LL);

        col1[0] = (ReiiVec4){i * 0.0025f, 0, 0.1f, 1};
        pos1->x = par_mesh->points[tri_vert0_idx * 3 + 0] * scale + offset_x;
        pos1->y = par_mesh->points[tri_vert0_idx * 3 + 1] * scale + offset_y;
        pos1->z = par_mesh->points[tri_vert0_idx * 3 + 2] * scale + offset_z;
        pos1->w = 1;

        col2[0] = (ReiiVec4){i * 0.0025f, 0, 0.1f, 1};
        pos2->x = par_mesh->points[tri_vert1_idx * 3 + 0] * scale + offset_x;
        pos2->y = par_mesh->points[tri_vert1_idx * 3 + 1] * scale + offset_y;
        pos2->z = par_mesh->points[tri_vert1_idx * 3 + 2] * scale + offset_z;
        pos2->w = 1;

        col3[0] = (ReiiVec4){i * 0.0025f, 0, 0.1f, 1};
        pos3->x = par_mesh->points[tri_vert2_idx * 3 + 0] * scale + offset_x;
        pos3->y = par_mesh->points[tri_vert2_idx * 3 + 1] * scale + offset_y;
        pos3->z = par_mesh->points[tri_vert2_idx * 3 + 2] * scale + offset_z;
        pos3->w = 1;
      }
    }
    // Draw a scene of par meshes
    {
      const par_shapes_mesh * par_meshes[] = {
        open_cylinder,
        disk_cylinder,
        dome,
        rect,
        donut
      };

      float scale = 1.f;
      float offset_x = 6.f;
      float offset_y = 0.f;
      float offset_z = 0.f;

      for (int j = 0; j < countof(par_meshes); j += 1) {
        const par_shapes_mesh * par_mesh = par_meshes[j];

        for (int i = 0; i < par_mesh->ntriangles; i += 1) {
          const uint64_t tri_vert2_idx = par_mesh->triangles[i * 3 + 0];
          const uint64_t tri_vert1_idx = par_mesh->triangles[i * 3 + 1];
          const uint64_t tri_vert0_idx = par_mesh->triangles[i * 3 + 2];

          ReiiVec4 * col1 = ctUniStackPushFL(&col_stack, sizeof(ReiiVec4), FF, LL);
          ReiiVec4 * col2 = ctUniStackPushFL(&col_stack, sizeof(ReiiVec4), FF, LL);
          ReiiVec4 * col3 = ctUniStackPushFL(&col_stack, sizeof(ReiiVec4), FF, LL);
          ReiiVec4 * pos1 = ctUniStackPushFL(&pos_stack, sizeof(ReiiVec4), FF, LL);
          ReiiVec4 * pos2 = ctUniStackPushFL(&pos_stack, sizeof(ReiiVec4), FF, LL);
          ReiiVec4 * pos3 = ctUniStackPushFL(&pos_stack, sizeof(ReiiVec4), FF, LL);

          col1[0] = (ReiiVec4){i * 0.0025f, 0, 0.1f, 1};
          pos1->x = par_mesh->points[tri_vert0_idx * 3 + 0] * scale + offset_x;
          pos1->y = par_mesh->points[tri_vert0_idx * 3 + 1] * scale + offset_y;
          pos1->z = par_mesh->points[tri_vert0_idx * 3 + 2] * scale + offset_z;
          pos1->w = 1;

          col2[0] = (ReiiVec4){i * 0.0025f, 0, 0.1f, 1};
          pos2->x = par_mesh->points[tri_vert1_idx * 3 + 0] * scale + offset_x;
          pos2->y = par_mesh->points[tri_vert1_idx * 3 + 1] * scale + offset_y;
          pos2->z = par_mesh->points[tri_vert1_idx * 3 + 2] * scale + offset_z;
          pos2->w = 1;

          col3[0] = (ReiiVec4){i * 0.0025f, 0, 0.1f, 1};
          pos3->x = par_mesh->points[tri_vert2_idx * 3 + 0] * scale + offset_x;
          pos3->y = par_mesh->points[tri_vert2_idx * 3 + 1] * scale + offset_y;
          pos3->z = par_mesh->points[tri_vert2_idx * 3 + 2] * scale + offset_z;
          pos3->w = 1;
        }
      }
    }
    reiiCommandRenderTargetSet(ctx, list, outputdstex, outputmstex, outputmstex->texture);
    reiiCommandMeshLaunchThreads(ctx, list, 0, pos_stack.bytesCountTaken / sizeof(ReiiVec4), 0, 1);
    reiiCommandRenderTargetEnd(ctx, list);
    reiiCommandResolveMsaaColorTexture(ctx, list, outputmstex, outputtex);
    vfBatchBarrierMemory(ctx, batch, FF, LL);
    vfBatchEnd(ctx, batch, FF, LL);
    ctUniStackResetFL(&pos_stack, FF, LL);
    ctUniStackResetFL(&col_stack, FF, LL);

    RedHandleCalls batchRaw = vfBatchGetRawHandle(ctx, batch, FF, LL);
    uint64_t wait = vfAsyncBatchExecuteRaw(ctx, 1, &batchRaw, 1, &gpu_thread, array65536, FF, LL);
    vfAsyncWaitToFinish(ctx, wait, FF, LL);

    gpu_thread_t gpu_threads[2] = {gpu_thread, 0};
    vfAsyncDrawImageRaw(ctx, outputtex->image.handle, NULL, 2, gpu_threads, array65536, FF, LL);

    mouse_x_prev = mouse_x;
    mouse_y_prev = mouse_y;
    mouse_right_mouse_button_state_prev = mouse_right_mouse_button_state;
  }

  vfAllQueuesWaitIdle(ctx, FF, LL);

  vfGpuThreadDestroy(ctx, gpu_thread);

  par_shapes_free_mesh(sphere);
  par_shapes_free_mesh(cube);
  par_shapes_free_mesh(dodecahedron);
  par_shapes_free_mesh(open_cylinder);
  par_shapes_free_mesh(disk_cylinder);
  par_shapes_free_mesh(dome);
  par_shapes_free_mesh(rect);
  par_shapes_free_mesh(donut);

  reiiDestroyEx(ctx, GPU_EXTRA_REII_DESTROY_TYPE_COMMAND_LIST, list);
  reiiDestroyEx(ctx, GPU_EXTRA_REII_DESTROY_TYPE_TEXTURE, outputmstex);
  reiiDestroyEx(ctx, GPU_EXTRA_REII_DESTROY_TYPE_TEXTURE, outputtex);
  reiiDestroyEx(ctx, GPU_EXTRA_REII_DESTROY_TYPE_TEXTURE, outputdstex);
  reiiDestroyEx(ctx, GPU_EXTRA_REII_DESTROY_TYPE_TEXTURE_MEMORY, &outputMSTexMemory);
  reiiDestroyEx(ctx, GPU_EXTRA_REII_DESTROY_TYPE_TEXTURE_MEMORY, &outputTexMemory);
  reiiDestroyEx(ctx, GPU_EXTRA_REII_DESTROY_TYPE_TEXTURE_MEMORY, &outputDSTexMemory);
  reiiDestroyEx(ctx, GPU_EXTRA_REII_DESTROY_TYPE_MESH_STATE, &mesh_state);
  uint64_t ids[] = {
    batch,
  };
  vfIdDestroy(countof(ids), ids, FF, LL);
  vfeReBARFreeShared(ctx, &vertexDataHandles);
  vfContextDeinit(ctx, FF, LL);
  glfwTerminate();
}

void ctUniStackCallbackError(CtUniStack * stack, const char * error, const char * functionName, const char * optionalFile, int optionalLine) {
  red2Crash(error, functionName, NULL, optionalFile, optionalLine);
}
