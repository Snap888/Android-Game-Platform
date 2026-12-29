#include "agp/vulkan/android_surface.hpp"
#if defined(__ANDROID__)
#include <vulkan/vulkan_android.h>
namespace agp::vulkan {
VkResult create_android_surface(VkInstance instance,ANativeWindow* window,const VkAllocationCallbacks* allocator,VkSurfaceKHR* surface) noexcept {
 if(instance==VK_NULL_HANDLE||window==nullptr||surface==nullptr)return VK_ERROR_INITIALIZATION_FAILED;
 auto fn=reinterpret_cast<PFN_vkCreateAndroidSurfaceKHR>(vkGetInstanceProcAddr(instance,"vkCreateAndroidSurfaceKHR"));
 if(!fn)return VK_ERROR_EXTENSION_NOT_PRESENT;
 VkAndroidSurfaceCreateInfoKHR info{VK_STRUCTURE_TYPE_ANDROID_SURFACE_CREATE_INFO_KHR};info.window=window;return fn(instance,&info,allocator,surface);
}
}
#endif
