#pragma once

#include <volk.h>

namespace vk_cmd
{
inline void vk_img_layout_transition(VkCommandBuffer cmd_buffer, VkImage img,
                                     VkImageLayout old_layout,
                                     VkImageLayout new_layout,
                                     uint32_t family_index)
{
    VkImageSubresourceRange subresource_range = {};
    subresource_range.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    subresource_range.baseMipLevel = 0;
    subresource_range.levelCount = 1;
    subresource_range.baseArrayLayer = 0;
    subresource_range.layerCount = 1;
    VkImageMemoryBarrier img_mem_barrier = {};
    img_mem_barrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
    img_mem_barrier.pNext = nullptr;
    img_mem_barrier.srcAccessMask = VK_ACCESS_NONE;
    img_mem_barrier.dstAccessMask = VK_ACCESS_NONE;
    img_mem_barrier.oldLayout = old_layout;
    img_mem_barrier.newLayout = new_layout;
    img_mem_barrier.srcQueueFamilyIndex = family_index;
    img_mem_barrier.dstQueueFamilyIndex = family_index;
    img_mem_barrier.image = img;
    img_mem_barrier.subresourceRange = subresource_range;

    vkCmdPipelineBarrier(cmd_buffer, VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,
                         VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT, 0, 0, nullptr, 0,
                         nullptr, 1, &img_mem_barrier);
}

inline void vk_depth_img_layout_transition(VkCommandBuffer cmd_buffer,
                                           VkImage img,
                                           VkImageLayout old_layout,
                                           VkImageLayout new_layout,
                                           uint32_t family_index)
{
    VkImageSubresourceRange subresource_range = {};
    subresource_range.aspectMask = VK_IMAGE_ASPECT_DEPTH_BIT;
    subresource_range.baseMipLevel = 0;
    subresource_range.levelCount = 1;
    subresource_range.baseArrayLayer = 0;
    subresource_range.layerCount = 1;
    VkImageMemoryBarrier img_mem_barrier = {};
    img_mem_barrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
    img_mem_barrier.pNext = nullptr;
    img_mem_barrier.srcAccessMask = VK_ACCESS_NONE;
    img_mem_barrier.dstAccessMask = VK_ACCESS_NONE;
    img_mem_barrier.oldLayout = old_layout;
    img_mem_barrier.newLayout = new_layout;
    img_mem_barrier.srcQueueFamilyIndex = family_index;
    img_mem_barrier.dstQueueFamilyIndex = family_index;
    img_mem_barrier.image = img;
    img_mem_barrier.subresourceRange = subresource_range;

    vkCmdPipelineBarrier(cmd_buffer, VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,
                         VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT, 0, 0, nullptr, 0,
                         nullptr, 1, &img_mem_barrier);
}

inline void vk_img_copy(VkCommandBuffer cmd_buffer, VkExtent3D extent,
                        VkImage src, VkImage dst)
{
    VkImageCopy img_copy = {};
    img_copy.srcSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    img_copy.srcSubresource.mipLevel = 0;
    img_copy.srcSubresource.baseArrayLayer = 0;
    img_copy.srcSubresource.layerCount = 1;
    img_copy.srcOffset = VkOffset3D{0, 0, 0};
    img_copy.dstSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    img_copy.dstSubresource.mipLevel = 0;
    img_copy.dstSubresource.baseArrayLayer = 0;
    img_copy.dstSubresource.layerCount = 1;
    img_copy.dstOffset = VkOffset3D{0, 0, 0};
    img_copy.extent = extent;

    vkCmdCopyImage(cmd_buffer, src, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, dst,
                   VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &img_copy);
}

inline void vk_img_blit(VkCommandBuffer cmd_buffer, VkOffset3D src_offset,
                        VkOffset3D dst_offset, VkImage src, VkImage dst)
{
    VkImageSubresourceLayers src_layers = {};
    src_layers.aspectMask = {VK_IMAGE_ASPECT_COLOR_BIT};
    src_layers.baseArrayLayer = 0;
    src_layers.layerCount = 1;

    VkImageSubresourceLayers dst_layers = {};
    dst_layers.aspectMask = {VK_IMAGE_ASPECT_COLOR_BIT};
    dst_layers.baseArrayLayer = 0;
    dst_layers.layerCount = 1;

    VkImageBlit img_blit = {};
    img_blit.srcSubresource = src_layers;
    img_blit.srcOffsets[1] = src_offset;
    img_blit.dstSubresource = dst_layers;
    img_blit.dstOffsets[1] = dst_offset;

    vkCmdBlitImage(cmd_buffer, src, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, dst,
                   VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &img_blit,
                   VK_FILTER_LINEAR);
}
} // namespace vk_cmd
