#pragma once
#if defined(__ANDROID__)
#include <android/native_window.h>
#include <vulkan/vulkan.h>
namespace agp::vulkan {
// Enable VK_KHR_surface and VK_KHR_android_surface on VkInstance first.
[[nodiscard]] VkResult create_android_surface(VkInstance,ANativeWindow*,const VkAllocationCallbacks*,VkSurfaceKHR*) noexcept;
}
#endif
