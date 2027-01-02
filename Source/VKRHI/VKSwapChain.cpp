#include <VKRHI/VKSwapChain.h>

#include <Config/Config.h>

#include <VKRHI/VKInstance.h>
#include <VKRHI/VKDevice.h>
#include <VKRHI/Resources/VKImage.h>
#include <VKRHI/Resources/VKImageView.h>
#include <VKRHI/VKQueue.h>
#include <VKRHI/VKFence.h>

#include <string>

#define VK_USE_PLATFORM_WIN32_KHR
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <vulkan/vulkan_win32.h>

void VKSwapChain::CreateSwapChain(IInstance* _instance, IDevice* _device, const Description& _description)
{
    const VkInstance instance = _instance->CastToVK()->GetRaw();
    const VkPhysicalDevice pDevice = _device->CastToVK()->GetPhysicalDevice();
    const VkDevice lDevice = _device->CastToVK()->GetLogicalDevice();

    const VkWin32SurfaceCreateInfoKHR surfaceCI{
        .sType = VK_STRUCTURE_TYPE_WIN32_SURFACE_CREATE_INFO_KHR,
        .hinstance = _description.instance,
        .hwnd = _description.hwnd
    };

    VkResult result = vkCreateWin32SurfaceKHR(instance, &surfaceCI, nullptr, &m_Surface);
    HOUNOU_ASSERT(result == VK_SUCCESS, L"Failed to create Win32 surface!");

    HOUNOU_INFO(Vulkan, L"Win32 surface successfully created!", L"");

    const VkSwapchainCreateInfoKHR swapChainCI = CreateSwapChainInfo(lDevice, pDevice, m_Surface, _description.width, _description.height);

    result = vkCreateSwapchainKHR(lDevice, &swapChainCI, nullptr, &m_SwapChain);
    HOUNOU_ASSERT(result == VK_SUCCESS, L"Failed to create SwapChain!");

    HOUNOU_INFO(Vulkan, L"SwapChain successfully created!", std::format(L"Size: {}x{}", _description.width, _description.height));

    CreateSwapChainImages(_device, _description.width, _description.height);

    CreateSwapChainSyncObjects(_device);
}

void VKSwapChain::RecreateSwapChain(IDevice* _device, const Description& _description)
{
    const VkSurfaceKHR surface = m_Surface;
    const VkPhysicalDevice pDevice = _device->CastToVK()->GetPhysicalDevice();
    const VkDevice lDevice = _device->CastToVK()->GetLogicalDevice();

    VkSwapchainCreateInfoKHR swapChainCI = CreateSwapChainInfo(lDevice, pDevice, surface, _description.width, _description.height);
    swapChainCI.oldSwapchain = m_SwapChain;

    VkSwapchainKHR swapChain = VK_NULL_HANDLE;
    const VkResult result = vkCreateSwapchainKHR(lDevice, &swapChainCI, nullptr, &swapChain);
    HOUNOU_ASSERT(result == VK_SUCCESS, L"Failed to re-create SwapChain!");

    HOUNOU_INFO(Vulkan, L"SwapChain successfully re-created!", std::format(L"New size: {}x{}", _description.width, _description.height));

    DestroySwapChainImages(_device);

    vkDestroySwapchainKHR(lDevice, m_SwapChain, nullptr);

    m_SwapChain = swapChain;

    CreateSwapChainImages(_device, _description.width, _description.height);
}

void VKSwapChain::DestroySwapChain(IInstance* _instance, IDevice* _device)
{
    const VkInstance instance = _instance->CastToVK()->GetRaw();
    const VkDevice lDevice = _device->CastToVK()->GetLogicalDevice();

    DestroySwapChainImages(_device);

    DestroySwapChainSyncObjects(_device);

    vkDestroySwapchainKHR(lDevice, m_SwapChain, nullptr);

    HOUNOU_INFO(Vulkan, L"SwapChain destroyed!", L"");

    vkDestroySurfaceKHR(instance, m_Surface, nullptr);

    HOUNOU_INFO(Vulkan, L"Surface destroyed!", L"");
}

uint32_t VKSwapChain::Acquire(IDevice* _device, uint32_t _frameIndex)
{
    const VkDevice lDevice = _device->CastToVK()->GetLogicalDevice();

    const uint64_t completedValue = p_SwapChainFence->GetCompletedValue(_device);
    
    if (completedValue < p_FenceValues[_frameIndex])
    {
        p_SwapChainFence->WaitCPU(_device, p_FenceValues[_frameIndex]);
    }

    const VkResult result = vkAcquireNextImageKHR(lDevice, m_SwapChain, UINT64_MAX, m_ImageSemaphores[_frameIndex]->m_Semaphore, VK_NULL_HANDLE, &p_CurrentImageIndex);
    HOUNOU_ASSERT(result == VK_SUCCESS, L"Failed to acquire next SwapChain image!");

    const uint64_t signalValue = ++p_NextFenceValue;
    p_FenceValues[_frameIndex] = signalValue;

    return p_CurrentImageIndex;
}

void VKSwapChain::Present(IDevice* _device, IQueue* _presentQueue, uint32_t _frameIndex)
{
    const VkDevice lDevice = _device->CastToVK()->GetLogicalDevice();
    const VkQueue queue = _presentQueue->CastToVK()->GetRaw();

    VkPresentInfoKHR presentInfo{
        .sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR,
        .waitSemaphoreCount = 1,
        .pWaitSemaphores = &m_RenderFinishedSemaphores[p_CurrentImageIndex]->m_Semaphore,
        .swapchainCount = 1,
        .pSwapchains = &m_SwapChain,
        .pImageIndices = &p_CurrentImageIndex
    };

    const VkResult result = vkQueuePresentKHR(queue, &presentInfo);
    HOUNOU_ASSERT(result == VK_SUCCESS, L"Failed to present new SwapChain image!");
}

std::vector<SyncPoint> VKSwapChain::GetWaitPoints(uint32_t _frameIndex)
{
    const SyncPoint imageWaitPoint{
        .fence          =   m_ImageSemaphores[_frameIndex],
        .fenceValue     =   0
    };

    return { imageWaitPoint };
}

std::vector<SyncPoint> VKSwapChain::GetSignalPoints(uint32_t _frameIndex)
{
    const SyncPoint fenceWaitPoint{
        .fence          =   p_SwapChainFence,
        .fenceValue     =   p_FenceValues[_frameIndex]
    };

    const SyncPoint renderSignalpoint{
        .fence          =   m_RenderFinishedSemaphores[p_CurrentImageIndex],
        .fenceValue     =   0
    };

    return { fenceWaitPoint, renderSignalpoint };
}

void VKSwapChain::CreateSwapChainImages(IDevice* _device, uint32_t _width, uint32_t _height)
{
    const VkDevice lDevice = _device->CastToVK()->GetLogicalDevice();

    vkGetSwapchainImagesKHR(lDevice, m_SwapChain, &p_SwapChainImagesCount, nullptr);
    std::vector<VkImage> scImages = std::vector<VkImage>(p_SwapChainImagesCount);
    vkGetSwapchainImagesKHR(lDevice, m_SwapChain, &p_SwapChainImagesCount, scImages.data());

    const IImage::Description desc{
        .width = _width,
        .height = _height,
        .format = IImage::Format::HONOU_FORMAT_R8G8B8A8_UNORM
    };

    // TODO: Rework
    for (size_t i = 0; i < p_SwapChainImagesCount; ++i)
    {
        VKImage* image = new VKImage();
        image->CreateSwapChainImage(_device, scImages[i], desc);
        std::string name = "Hounou RHI - Swap Chain Image " + std::to_string(i);
        image->SetName(_device, name.c_str());
        p_SwapChainImages.emplace_back(image);

        VKImageView* scRTV = new VKImageView();
        scRTV->CreateImageView(_device, image, IImageView::Type::HOUNOU_IMAGE_VIEW_TYPE_RTV);
        p_SwapChainImageViews.emplace_back(scRTV);
    }
}

void VKSwapChain::DestroySwapChainImages(IDevice* _device)
{
    for (size_t i = 0; i < p_SwapChainImagesCount; ++i)
    {
        p_SwapChainImages[i]->CastToVK()->DestroySwapChainImage(_device);
        delete p_SwapChainImages[i];

        p_SwapChainImageViews[i]->DestroyImageView(_device);
        delete p_SwapChainImageViews[i];
    }

    p_SwapChainImages.clear();
    p_SwapChainImageViews.clear();
}

void VKSwapChain::CreateSwapChainSyncObjects(IDevice* _device)
{
    VkDevice const lDevice = _device->CastToVK()->GetLogicalDevice();

    const VkSemaphoreCreateInfo semaphoreCI{
        .sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO
    };

    for (size_t i = 0; i < ISwapChain::MAX_FRAMES_IN_FLIGHT; ++i)
    {
        m_ImageSemaphores[i] = new VKFence();
        vkCreateSemaphore(lDevice, &semaphoreCI, VK_NULL_HANDLE, &m_ImageSemaphores[i]->m_Semaphore);

        std::string name = "Hounou RHI - Image Semaphore " + std::to_string(i);

        const VkDebugUtilsObjectNameInfoEXT objectNameInfo{
            .sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_OBJECT_NAME_INFO_EXT,
            .objectType = VK_OBJECT_TYPE_SEMAPHORE,
            .objectHandle = reinterpret_cast<uint64_t>(m_ImageSemaphores[i]->m_Semaphore),
            .pObjectName = name.c_str()
        };

        Hounou::Internal::vkSetDebugUtilsObjectNameEXT(lDevice, &objectNameInfo);
    }

    m_RenderFinishedSemaphores.resize(p_SwapChainImagesCount);

    for (size_t i = 0; i < p_SwapChainImagesCount; ++i)
    {
        m_RenderFinishedSemaphores[i] = new VKFence();
        vkCreateSemaphore(lDevice, &semaphoreCI, VK_NULL_HANDLE, &m_RenderFinishedSemaphores[i]->m_Semaphore);

        std::string name = "Hounou RHI - Render Finished Semaphore " + std::to_string(i);

        const VkDebugUtilsObjectNameInfoEXT objectNameInfo{
            .sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_OBJECT_NAME_INFO_EXT,
            .objectType = VK_OBJECT_TYPE_SEMAPHORE,
            .objectHandle = reinterpret_cast<uint64_t>(m_RenderFinishedSemaphores[i]->m_Semaphore),
            .pObjectName = name.c_str()
        };

        Hounou::Internal::vkSetDebugUtilsObjectNameEXT(lDevice, &objectNameInfo);
    }

    p_SwapChainFence = new VKFence();
    p_SwapChainFence->CreateFence(_device);
    p_SwapChainFence->SetName(_device, "Hounou RHI - Swap Chain Fence");
}

void VKSwapChain::DestroySwapChainSyncObjects(IDevice* _device)
{
    VkDevice const lDevice = _device->CastToVK()->GetLogicalDevice();

    for (size_t i = 0; i < ISwapChain::MAX_FRAMES_IN_FLIGHT; ++i)
    {
        vkDestroySemaphore(lDevice, m_ImageSemaphores[i]->m_Semaphore, VK_NULL_HANDLE);
        delete m_ImageSemaphores[i];
    }

    for (size_t i = 0; i < p_SwapChainImagesCount; ++i)
    {
        vkDestroySemaphore(lDevice, m_RenderFinishedSemaphores[i]->m_Semaphore, VK_NULL_HANDLE);
        delete m_RenderFinishedSemaphores[i];
    }

    m_RenderFinishedSemaphores.clear();

    p_SwapChainFence->DestroyFence(_device);
    delete p_SwapChainFence;
}

VkSwapchainCreateInfoKHR VKSwapChain::CreateSwapChainInfo(VkDevice _device, VkPhysicalDevice _physicalDevice, VkSurfaceKHR _surface, uint32_t _width, uint32_t _height)
{
    VkSurfaceCapabilitiesKHR surfaceCaps{};
    vkGetPhysicalDeviceSurfaceCapabilitiesKHR(_physicalDevice, _surface, &surfaceCaps);

    VkExtent2D scExtent{ surfaceCaps.currentExtent };
    if (surfaceCaps.currentExtent.width == 0xFFFFFFFF)
        return VkSwapchainCreateInfoKHR();

    const IImage::Format scFormat = IImage::Format::HONOU_FORMAT_R8G8B8A8_UNORM;
    const VkFormat imageFormat = MapToVkFormat(scFormat);

    VkSwapchainCreateInfoKHR swapChainCI{
        .sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR,

        .surface = _surface,
        .minImageCount = surfaceCaps.minImageCount,
        .imageFormat = imageFormat,
        .imageColorSpace = VK_COLOR_SPACE_SRGB_NONLINEAR_KHR,

        .imageExtent{
            .width = scExtent.width,
            .height = scExtent.height,
        },

        .imageArrayLayers = 1,
        .imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT,
        .preTransform = VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR,
        .compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR,
        .presentMode = VK_PRESENT_MODE_IMMEDIATE_KHR
    };

    return swapChainCI;
}
