#if 0
set -x
rm *.o

gcc -c $@ -march=native ../../vkfast.c /home/linuxbrew/RedGpuSDK/redgpu.c /home/linuxbrew/RedGpuSDK/redgpu_2.c /home/linuxbrew/RedGpuSDK/redgpu_32.c
g++ -c $@ -march=native -DRR_STATIC_LIBRARY -I"../../extra/Modified Vulkan/include/" ../../extra/Modified\ RadeonRays\ 2.0/*.cpp
g++ $@ -march=native -DRR_STATIC_LIBRARY main.cpp *.o -I"../../extra/Modified Vulkan/include/" -I/home/linuxbrew/.linuxbrew/include/ -I/home/linuxbrew/.linuxbrew/Cellar/xorgproto/2025.1/include/ -I/var/home/linuxbrew/.linuxbrew/Cellar/libxcb/1.17.0/include/ /home/linuxbrew/.linuxbrew/Cellar/glfw/3.5.1/lib/libglfw3.a /home/linuxbrew/.linuxbrew/lib/libX11.so /home/linuxbrew/.linuxbrew/lib/libvulkan.so -lm

exit
*/ lol
#endif

#include "../../vkfast.h"
#include "../../vkfast_ids.h"
#include "../../extra/vkFast Extensions/ReBAR/vkfast_ext_rebar.h"
#define VKFAST_EXAMPLES_COMMON_INCLUDE_GLFW3
#include "../Common/vkfast_examples_common.h"

#define TINYBVH_IMPLEMENTATION
#include "../../extra/Modified TinyBVH/tiny_bvh.h"
#include "../../extra/Modified RadeonRays 2.0/radeon_rays.h"
// RR 2.0 low level:
#include "../../extra/Modified RadeonRays 2.0/radeon_rays_impl.h"
#include "../../extra/Modified RadeonRays 2.0/calc_holder.h"
#include "../../extra/Modified RadeonRays 2.0/descriptor_set_group.h"
#include "../../extra/Modified RadeonRays 2.0/queue.h"
#include "../../extra/Modified RadeonRays 2.0/command_pool.h"

using namespace tinybvh;

#include <vector> // For std::vector

#if defined(_WIN32)
  // For <profileapi.h>
  #if defined(_M_X64) || defined(__x86_64__)
    #define _AMD64_
  #elif defined(_M_IX86) || defined(__i386__)
    #define _X86_
  #elif defined(_M_ARM64) || defined(__aarch64__)
    #define _ARM64_
  #endif
  #include <profileapi.h> // For QueryPerformanceFrequency
#endif

int main() {
#if defined(__MINGW32__)
  SetProcessDPIAware();
#elif defined(_WIN32)
  SetProcessDpiAwareness(PROCESS_PER_MONITOR_DPI_AWARE);
#endif

#if defined(_MSC_VER) && defined(_DEBUG)
  _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif

#if defined(_WIN32)
  LARGE_INTEGER frequency = {0};
  REDGPU_2_EXPECTFL(QueryPerformanceFrequency(&frequency) == TRUE); // Query the frequency (ticks per second)
#endif

  #define window_w 800 // NOTE(Constantine): Hardcoded.
  #define window_h 450 // NOTE(Constantine): Hardcoded.
  const float aspect_ratio = 9.f / 16.f; // NOTE(Constantine): Hardcoded.

  glfwInit();
  glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
  glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
  GLFWwindow * window = glfwCreateWindow(window_w, window_h, "[vkFast] RT 3D Mesh Suzanne GPU RR 2.0 Low Level", 0, 0);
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

  gpu_handle_context_t ctx = vfContextInit(0, NULL, FF, LL);
  vfWindowFullscreen(ctx, window_handle, "[vkFast] RT 3D Mesh Suzanne GPU RR 2.0 Low Level", 700, 700, 0, RED_PRESENT_VSYNC_MODE_ON, FF, LL);

  const unsigned array65536[2] = {65536, 65536};

  gpu_thread_t gpu_thread = NULL;
  vfGpuThreadCreate(ctx, 1, &gpu_thread, NULL, FF, LL);

  // Low level vkFast and REDGPU:
  vf_handle_context_t * vfctx = (vf_handle_context_t *)ctx;
  RedCallProceduresAndAddresses addrs = {0};
  redGetCallProceduresAndAddresses(vfctx->context, vfctx->gpu, &addrs, NULL, FF, LL, NULL);

  // To free
  VfeReBARMallocShared pixelsHandles = {0};
  unsigned char * pixels = (unsigned char *)vfeReBARMallocShared(ctx, 4 * window_h * window_w, &pixelsHandles);
  REDGPU_2_EXPECTFL(pixels != NULL);

  float suzanne[] = {
    #include "../../extra/3D Mesh Suzanne Head/3d_mesh_vertices_suzanne_head.h"
  };
  
  const uint64_t vertex_count = (sizeof(suzanne) / sizeof(float)) / 3;

  // NOTE(Constantine): MSAA
  // "19.2.4 Specification of Sample Positions":
  // https://microsoft.github.io/DirectX-Specs/d3d/archive/D3D11_3_FunctionalSpec.htm#19.2.4%20Specification%20of%20Sample%20Positions
  float msaa_offsets_table_x2_x[2]   = { 4, -4};
  float msaa_offsets_table_x2_y[2]   = { 4, -4};
  float msaa_offsets_table_x4_x[4]   = {-2,  6, -6,  2};
  float msaa_offsets_table_x4_y[4]   = {-6, -2,  2,  6};
  float msaa_offsets_table_x8_x[8]   = { 1, -1,  5, -3, -5, -7,  3,  7};
  float msaa_offsets_table_x8_y[8]   = {-3,  3,  1, -5,  5, -1,  7, -7};
  float msaa_offsets_table_x16_x[16] = { 1, -1, -3,  4, -5,  2,  5,  3, -2,  0, -4, -6, -8,  7,  6, -7};
  float msaa_offsets_table_x16_y[16] = { 1, -3,  2, -1, -2,  5,  3, -5,  6, -7, -6,  4,  0, -4,  7, -8};
  // Converting to a -0.5 to 0.5 range:
  for (int i = 0; i < 2;  i += 1) { msaa_offsets_table_x2_x[i]  /= 16.f; }
  for (int i = 0; i < 2;  i += 1) { msaa_offsets_table_x2_y[i]  /= 16.f; }
  for (int i = 0; i < 4;  i += 1) { msaa_offsets_table_x4_x[i]  /= 16.f; }
  for (int i = 0; i < 4;  i += 1) { msaa_offsets_table_x4_y[i]  /= 16.f; }
  for (int i = 0; i < 8;  i += 1) { msaa_offsets_table_x8_x[i]  /= 16.f; }
  for (int i = 0; i < 8;  i += 1) { msaa_offsets_table_x8_y[i]  /= 16.f; }
  for (int i = 0; i < 16; i += 1) { msaa_offsets_table_x16_x[i] /= 16.f; }
  for (int i = 0; i < 16; i += 1) { msaa_offsets_table_x16_y[i] /= 16.f; }

  #define msaaSamplesCount 1

  #if msaaSamplesCount == 1
  float msaa_samples_offset_table_x[1] = {0};
  float msaa_samples_offset_table_y[1] = {0};
  #endif
  #if msaaSamplesCount == 2
  float * msaa_samples_offset_table_x = &msaa_offsets_table_x2_x[0];
  float * msaa_samples_offset_table_y = &msaa_offsets_table_x2_y[0];
  #endif
  #if msaaSamplesCount == 4
  float * msaa_samples_offset_table_x = &msaa_offsets_table_x4_x[0];
  float * msaa_samples_offset_table_y = &msaa_offsets_table_x4_y[0];
  #endif
  #if msaaSamplesCount == 8
  float * msaa_samples_offset_table_x = &msaa_offsets_table_x8_x[0];
  float * msaa_samples_offset_table_y = &msaa_offsets_table_x8_y[0];
  #endif
  #if msaaSamplesCount == 16
  float * msaa_samples_offset_table_x = &msaa_offsets_table_x16_x[0];
  float * msaa_samples_offset_table_y = &msaa_offsets_table_x16_y[0];
  #endif

  bvhvec3 camera_axis_x = bvhvec3(1, 0, 0);
  bvhvec3 camera_axis_y = bvhvec3(0, 1, 0);
  bvhvec3 camera_axis_z = bvhvec3(0, 0, 1);

  float camera_pos[3]  = {0, 0, -5};
  float camera_quat[4] = {0, 0, 0, 1};

  glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

  glfwPollEvents();
  double mouse_x = 0;
  double mouse_y = 0;
  glfwGetCursorPos(window, &mouse_x, &mouse_y);
  double mouse_x_prev = mouse_x;
  double mouse_y_prev = mouse_y;

  // To free
  int * vertex_index = (int *)red32MemoryCalloc(sizeof(int) * 3 * vertex_count);
  REDGPU_2_EXPECTFL(vertex_index != NULL);
  // To free
  int * indexes_per_triangle_count = (int *)red32MemoryCalloc(sizeof(int) * vertex_count);
  REDGPU_2_EXPECTFL(indexes_per_triangle_count != NULL);
  for (uint64_t i = 0, index = 0; i < vertex_count; i += 1) {
    vertex_index[i * 3 + 0] = index++;
    vertex_index[i * 3 + 1] = index++;
    vertex_index[i * 3 + 2] = index++;
    indexes_per_triangle_count[i] = 3;
  }

  // Radeon Rays
  RadeonRays::IntersectionApi * api = RadeonRays::IntersectionApi::Create(0);
  REDGPU_2_EXPECTFL(api != NULL);
  RadeonRays::Shape * shape = api->CreateMesh(suzanne, vertex_count, 3 * sizeof(float), vertex_index, 0, indexes_per_triangle_count, vertex_count / 3);
  REDGPU_2_EXPECTFL(shape != NULL);
  api->AttachShape(shape);
  api->Commit();

  profileBegin("rays buffer allocations");
  RadeonRays::Buffer * rays_buffer = api->CreateBuffer(window_h * window_w * msaaSamplesCount * sizeof(RadeonRays::ray), NULL);
  RadeonRays::Buffer * hits_buffer = api->CreateBufferReadback(window_h * window_w * msaaSamplesCount * sizeof(RadeonRays::Intersection), NULL);
  profileEnd("rays buffer allocations");

  while (glfwWindowShouldClose(window) == 0) {
    profileBegin("frame");

    glfwPollEvents();

    glfwGetCursorPos(window, &mouse_x, &mouse_y);

    profileBegin("camera xforms");
    // NOTE(Constantine):
    // Camera quaternion rotation and translation.
    const float mouse_move_sensitivity = 0.0035f;
    const float camera_move_speed = 0.1f;
    {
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
  
      quatMul(camera_quat, camera_quat, rot_x);
      quatMul(camera_quat, rot_y, camera_quat);

      float side_vec[3] = {1, 0, 0};
      float   up_vec[3] = {0, 1, 0};
      float  dir_vec[3] = {0, 0, 1};
      quatRotateVec3Fast(side_vec, side_vec, camera_quat);
      quatRotateVec3Fast(  up_vec,   up_vec, camera_quat);
      quatRotateVec3Fast( dir_vec,  dir_vec, camera_quat);

      camera_axis_x.x = side_vec[0];
      camera_axis_x.y = side_vec[1];
      camera_axis_x.z = side_vec[2];

      camera_axis_y.x = up_vec[0];
      camera_axis_y.y = up_vec[1];
      camera_axis_y.z = up_vec[2];

      camera_axis_z.x = dir_vec[0];
      camera_axis_z.y = dir_vec[1];
      camera_axis_z.z = dir_vec[2];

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

      vec3Add(camera_pos, camera_pos, move_vec_normalized);
    }
    profileEnd("camera xforms");

    bvhvec3 up = camera_axis_y * aspect_ratio;
    bvhvec3 C  = 2 * camera_axis_z;
    bvhvec3 p1 = C - camera_axis_x + up;
    bvhvec3 p2 = C + camera_axis_x + up;
    bvhvec3 p3 = C - camera_axis_x - up;

    std::vector<RadeonRays::ray> rays_vector;

    rays_vector.resize(window_h * window_w * msaaSamplesCount);

    profileBegin("rays prepare");
    #pragma omp parallel for
    for (int y = 0; y < window_h; y += 1)
    {
      #pragma omp parallel for
      for (int x = 0; x < window_w; x += 1)
      {
        float sum = 0;
        RadeonRays::ray rays[msaaSamplesCount];
        for (int s = 0; s < msaaSamplesCount; s += 1) {
          float u = (float)(x + 0.5f + msaa_samples_offset_table_x[s]) / (float)(window_w);
          float v = (float)(y + 0.5f + msaa_samples_offset_table_y[s]) / (float)(window_h);
          bvhvec3 P = p1 + u * (p2 - p1) + v * (p3 - p1);
          bvhvec3 P_normalized = tinybvh_normalize(P);
          RadeonRays::ray ray;
          ray.o.x = camera_pos[0];
          ray.o.y = camera_pos[1];
          ray.o.z = camera_pos[2];
          ray.d.x = P_normalized.x;
          ray.d.y = P_normalized.y;
          ray.d.z = P_normalized.z;

          rays[s] = ray;
        }
        for (int s = 0; s < msaaSamplesCount; s += 1) {
          rays_vector[y * (uint64_t)window_w * msaaSamplesCount + x * msaaSamplesCount + s] = rays[s];
        }
      }
    }
    profileEnd("rays prepare");

    profileBegin("rays data write");
    {
      RadeonRays::ray * rays_write = NULL;
      {
        RadeonRays::Event * e = NULL;
        profileBegin("api->MapBuffer();");
        api->MapBuffer(rays_buffer, RadeonRays::kMapWrite, 0, rays_vector.size() * sizeof(RadeonRays::ray), (void **)&rays_write, &e);
        profileEnd("api->MapBuffer();");
        profileBegin("e->Wait();");
        e->Wait();
        profileEnd("e->Wait();");
        api->DeleteEvent(e);
      }
      #pragma omp parallel for
      for (int64_t i = 0; i < rays_vector.size(); i += 1) {
        rays_write[i] = rays_vector[i];
      }
      {
        RadeonRays::Event * e = NULL;
        profileBegin("api->UnmapBuffer();");
        api->UnmapBuffer(rays_buffer, rays_write, &e);
        profileEnd("api->UnmapBuffer();");
        profileBegin("e->Wait();");
        e->Wait();
        profileEnd("e->Wait();");
        api->DeleteEvent(e);
        rays_write = NULL;
      }
    }
    profileEnd("rays data write");

    profileBegin("QueryIntersection");
    RadeonRays::IntersectionApiImpl * mapi = (RadeonRays::IntersectionApiImpl *)api;
    //mapi->m_device->QueryIntersection(rays_buffer, rays_vector.size(), hits_buffer, NULL, NULL);
    {
      uint64_t numrays = rays_vector.size();
      auto ray_buffer = static_cast<RadeonRays::CalcBufferHolder const*>(rays_buffer)->m_buffer.get();
      auto hit_buffer = static_cast<RadeonRays::CalcBufferHolder const*>(hits_buffer)->m_buffer.get();

      //mapi->m_device->m_intersector->QueryIntersection(0, ray_buffer, numrays, hit_buffer, NULL, NULL);
      {
        const int kWorkGroupSize = 64;
        int queueidx = 0;

        auto& func = mapi->m_device->m_intersector->m_gpudata->isect_func;

        // Set args
        int arg = 0;
        int offset = 0;

        func->SetArg(arg++, mapi->m_device->m_intersector->m_gpudata->bvh);
        func->SetArg(arg++, mapi->m_device->m_intersector->m_gpudata->vertices);
        func->SetArg(arg++, mapi->m_device->m_intersector->m_gpudata->faces);
        func->SetArg(arg++, mapi->m_device->m_intersector->m_gpudata->shapes);
        func->SetArg(arg++, ray_buffer);
        func->SetArg(arg++, sizeof(offset), &offset);
        func->SetArg(arg++, sizeof(numrays), &numrays);
        func->SetArg(arg++, hit_buffer);

        size_t localsize = kWorkGroupSize;
        size_t globalsize = ((numrays + kWorkGroupSize - 1) / kWorkGroupSize) * kWorkGroupSize;

        //mapi->m_device->m_intersector->m_device->Execute(func, queueidx, globalsize, localsize, NULL);
        {
          auto m_anvil_device = mapi->m_device->m_intersector->m_device->m_anvil_device;

          Calc::Function* vulkan_function = Calc::ConstCast<Calc::Function>( func );

          uint32_t number_of_parameters = (uint32_t)( vulkan_function->GetParameters().size() );

          // get the Function's descriptor set group
          Anvil::DescriptorSetGroup* new_descriptor_set = vulkan_function->GetDescriptorSetGroup();

          // if it's empty, this is 1st run of the Function so we have to create it
          if ( nullptr == new_descriptor_set )
          {
            // allocate it through Anvil
            new_descriptor_set = new Anvil::DescriptorSetGroup( m_anvil_device, false, 1U );

            // add bindings and items (Buffers) to the new* DSG
            for ( uint32_t i = 0; i < number_of_parameters; ++i )
            {
              const Calc::Buffer* parameter = vulkan_function->GetParameters()[ i ];
              Calc::Buffer* buffer = Calc::ConstCast<Calc::Buffer>( parameter );
              new_descriptor_set->add_binding( 0, i, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 1, VK_SHADER_STAGE_COMPUTE_BIT );
            }

            // set it to the Function to be reused during any subsequent run
            vulkan_function->SetDescriptorSetGroup( new_descriptor_set );
          }

          // bind new* items (Buffers), releasing the old ones
          for ( uint32_t i = 0; i < number_of_parameters; ++i )
          {
            const Calc::Buffer* parameter = vulkan_function->GetParameters()[ i ];
            Calc::Buffer* buffer = Calc::ConstCast<Calc::Buffer>( parameter );
            new_descriptor_set->set_binding_item( 0, i, buffer->GetAnvilBuffer() );
          }

          // get the Function's pipeline
          Anvil::ComputePipelineID pipeline_id = vulkan_function->GetPipelineID();

          // if it is invalid, this is 1st run of the Function so we have to create it
          if ( ~0u == pipeline_id )
          {
            // create the pipeline through Anvil with the shader module as a parameter
            m_anvil_device->get_compute_pipeline_manager()->add_regular_pipeline( vulkan_function->GetFunctionEntryPoint(), &pipeline_id );

            // attach the DSG to it
            m_anvil_device->get_compute_pipeline_manager()->attach_dsg_to_pipeline( pipeline_id, new_descriptor_set );

            // remember the pipeline for any seubsequent run
            vulkan_function->SetPipelineID( pipeline_id );
          }

          // indicate we'll be recording Vulkan commands to the CommandBuffer from now on
          mapi->m_device->m_intersector->m_device->StartRecording();

          // attach pipeline
          mapi->m_device->m_intersector->m_device->m_command_buffer->record_bind_pipeline( VK_PIPELINE_BIND_POINT_COMPUTE, pipeline_id );

          Anvil::PipelineLayout* pipeline_layout = m_anvil_device->get_compute_pipeline_manager()->get_compute_pipeline_layout( pipeline_id );
          Anvil::DescriptorSet* descriptor_set = new_descriptor_set->get_descriptor_set( 0 );

          // attach layout and 0 descriptor set (we don't use any other set currently)
          mapi->m_device->m_intersector->m_device->m_command_buffer->record_bind_descriptor_sets(
            VK_PIPELINE_BIND_POINT_COMPUTE,
            pipeline_layout,
            0,
            1,
            &descriptor_set,
            0,
            nullptr
          );

          // set memory barriers
          for ( uint32_t i = 0; i < number_of_parameters; ++i )
          {
            const Calc::Buffer* parameter = vulkan_function->GetParameters()[ i ];
            Calc::Buffer* buffer = Calc::ConstCast<Calc::Buffer>( parameter );

            Anvil::BufferBarrier bufferBarrier( VK_ACCESS_HOST_WRITE_BIT,
                                                VK_ACCESS_SHADER_READ_BIT | VK_ACCESS_SHADER_WRITE_BIT,
                                                mapi->m_device->m_intersector->m_device->GetQueue()->get_queue_family_index(),
                                                mapi->m_device->m_intersector->m_device->GetQueue()->get_queue_family_index(),
                                                buffer->GetAnvilBuffer(),
                                                0,
                                                buffer->GetSize() );

            mapi->m_device->m_intersector->m_device->m_command_buffer->record_pipeline_barrier( VK_PIPELINE_STAGE_ALL_COMMANDS_BIT,
                                                    VK_PIPELINE_STAGE_ALL_COMMANDS_BIT,
                                                    VK_FALSE,
                                                    0, nullptr,
                                                    1, &bufferBarrier);
            // tell buffer that we are used by this submit
            buffer->SetFenceId( mapi->m_device->m_intersector->m_device->GetFenceId() );
          }

          // dispatch the Function's shader module
          //mapi->m_device->m_intersector->m_device->m_command_buffer->record_dispatch( (uint32_t)globalsize, 1, 1 );
          addrs.redCallProcedureCompute((RedHandleCalls)mapi->m_device->m_intersector->m_device->m_command_buffer->m_command_buffer, (uint32_t)globalsize, 1, 1);

          // end recording
          mapi->m_device->m_intersector->m_device->EndRecording( false, NULL );

          // remove references to buffers. they were already referenced by the CommandBuffer.
          vulkan_function->UnreferenceParametersBuffers();
        }
      }
    }
    profileEnd("QueryIntersection");

    RadeonRays::Intersection * hits_readback = NULL;
    {
      profileBegin("api->MapBuffer();");
      api->MapBufferReadback(hits_buffer, RadeonRays::kMapRead, 0, window_h * window_w * msaaSamplesCount * sizeof(RadeonRays::Intersection), (void **)&hits_readback);
      profileEnd("api->MapBuffer();");
    }
    
    profileBegin("pixels array color average and write");
    #pragma omp parallel for
    for (int y = 0; y < window_h; y += 1)
    {
      #pragma omp parallel for
      for (int x = 0; x < window_w; x += 1)
      {
        float color_sum = 0;
        for (int s = 0; s < msaaSamplesCount; s += 1) {
          const uint64_t hits_idx = y * (uint64_t)window_w * msaaSamplesCount + x * msaaSamplesCount + s;
          color_sum += hits_readback[hits_idx].uvwt.w > 9999999 ? 0 : (110.f / hits_readback[hits_idx].uvwt.w);
        }

        float color_average = color_sum / (float)msaaSamplesCount;

        pixels[(y * window_w + x) * 4 + 0] = (unsigned char)color_average;
        pixels[(y * window_w + x) * 4 + 1] = (unsigned char)color_average;
        pixels[(y * window_w + x) * 4 + 2] = (unsigned char)color_average;
        pixels[(y * window_w + x) * 4 + 3] = 255;
      }
    }
    profileEnd("pixels array color average and write");

    {
      profileBegin("api->UnmapBuffer();");
      api->UnmapBufferReadback(hits_buffer, hits_readback);
      profileEnd("api->UnmapBuffer();");
      hits_readback = NULL;
    }

    profileBegin("vfAsyncDrawPixelsRaw();");
    gpu_thread_t gpu_threads[2] = {gpu_thread, 0};
    vfAsyncDrawPixelsRaw(ctx, &pixelsHandles.storageRaw, NULL, 2, gpu_threads, array65536, FF, LL);
    profileEnd("vfAsyncDrawPixelsRaw();");

    mouse_x_prev = mouse_x;
    mouse_y_prev = mouse_y;

    rays_vector.clear();

    profileEnd("frame");
  }

  vfAllQueuesWaitIdle(ctx, FF, LL);

  vfGpuThreadDestroy(ctx, gpu_thread);

  RadeonRays::IntersectionApi::Delete(api);
  api = NULL;

  vfeReBARFreeShared(ctx, &pixelsHandles);
  pixels = NULL;

  red32MemoryFree(indexes_per_triangle_count);
  indexes_per_triangle_count = NULL;

  red32MemoryFree(vertex_index);
  vertex_index = NULL;

  vfContextDeinit(ctx, FF, LL);
  glfwTerminate();
}
