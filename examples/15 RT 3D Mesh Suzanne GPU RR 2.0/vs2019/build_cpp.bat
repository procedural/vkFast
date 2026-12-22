cl /std:c11 /O2 /EHsc /DRR_STATIC_LIBRARY ^
  /I"..\..\..\extra\Modified RadeonRays 2.0" ^
  /I"..\..\..\extra\Modified Vulkan\include" ^
  "..\main.cpp" ^
  "C:\RedGpuSDK\redgpu.c" ^
  "C:\RedGpuSDK\redgpu_2.c" ^
  "C:\RedGpuSDK\redgpu_32.c" ^
  "..\..\..\vkfast.c" ^
  "..\..\..\extra\Modified RadeonRays 2.0\glsl_to_spirv.cpp" ^
  "..\..\..\extra\Modified RadeonRays 2.0\io.cpp" ^
  "..\..\..\extra\Modified RadeonRays 2.0\base_pipeline_manager.cpp" ^
  "..\..\..\extra\Modified RadeonRays 2.0\types.cpp" ^
  "..\..\..\extra\Modified RadeonRays 2.0\instance.cpp" ^
  "..\..\..\extra\Modified RadeonRays 2.0\device.cpp" ^
  "..\..\..\extra\Modified RadeonRays 2.0\descriptor_pool.cpp" ^
  "..\..\..\extra\Modified RadeonRays 2.0\physical_device.cpp" ^
  "..\..\..\extra\Modified RadeonRays 2.0\pipeline_layout.cpp" ^
  "..\..\..\extra\Modified RadeonRays 2.0\fence.cpp" ^
  "..\..\..\extra\Modified RadeonRays 2.0\descriptor_set_group.cpp" ^
  "..\..\..\extra\Modified RadeonRays 2.0\pipeline_layout_manager.cpp" ^
  "..\..\..\extra\Modified RadeonRays 2.0\descriptor_set.cpp" ^
  "..\..\..\extra\Modified RadeonRays 2.0\memory_block.cpp" ^
  "..\..\..\extra\Modified RadeonRays 2.0\shader_module.cpp" ^
  "..\..\..\extra\Modified RadeonRays 2.0\compute_pipeline_manager.cpp" ^
  "..\..\..\extra\Modified RadeonRays 2.0\descriptor_set_layout.cpp" ^
  "..\..\..\extra\Modified RadeonRays 2.0\command_pool.cpp" ^
  "..\..\..\extra\Modified RadeonRays 2.0\queue.cpp" ^
  "..\..\..\extra\Modified RadeonRays 2.0\command_buffer.cpp" ^
  "..\..\..\extra\Modified RadeonRays 2.0\buffer.cpp" ^
  "..\..\..\extra\Modified RadeonRays 2.0\calc.cpp" ^
  "..\..\..\extra\Modified RadeonRays 2.0\world.cpp" ^
  "..\..\..\extra\Modified RadeonRays 2.0\calc_intersection_device.cpp" ^
  "..\..\..\extra\Modified RadeonRays 2.0\options.cpp" ^
  "..\..\..\extra\Modified RadeonRays 2.0\plain_bvh_translator.cpp" ^
  "..\..\..\extra\Modified RadeonRays 2.0\fatnode_bvh_translator.cpp" ^
  "..\..\..\extra\Modified RadeonRays 2.0\radeon_rays.cpp" ^
  "..\..\..\extra\Modified RadeonRays 2.0\radeon_rays_impl.cpp" ^
  "..\..\..\extra\Modified RadeonRays 2.0\bvhstrategy.cpp" ^
  "..\..\..\extra\Modified RadeonRays 2.0\bvh2lstrategy.cpp" ^
  "..\..\..\extra\Modified RadeonRays 2.0\bvh.cpp" ^
  "..\..\..\extra\Modified RadeonRays 2.0\split_bvh.cpp" ^
  "..\..\..\extra\Modified RadeonRays 2.0\mesh.cpp" ^
  /link /STACK:64000000 ^
  "..\..\..\extra\Modified Vulkan\lib\vulkan-1.lib" ^
  kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib ^
  shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib
