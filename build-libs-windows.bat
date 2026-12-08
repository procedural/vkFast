mkdir libs
del /f /q "libs\*.*"
cl /LD /std:c11 /DALL_API_NON_STATIC /DVFE_REBAR_API_PRE="__declspec(dllexport)" /DVFE_REBAR_API_POST="" /DVFE_REBAR_IMPLEMENTATION /DREDGPU_2_USER_DECLSPEC="__declspec(dllexport)" C:\RedGpuSDK\redgpu.c C:\RedGpuSDK\redgpu_2.c C:\RedGpuSDK\redgpu_32.c vkfast.c "extra\vkFast Extensions\ReBAR\vkfast_ext_rebar.c" "extra/vkFast Extensions/REII/vkfast_ext_reii.c" /Fe:libs\vkfast.dll /link user32.lib
cl /LD /EHsc /std:c++17 "extra/Dear ImGui 2016/imgui_megafile.cpp" /Fe:libs\imgui-cb7e1c18b.dll
