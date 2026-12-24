#pragma once

#include <vector>
#include <volk.h>

#include "vk_mem_alloc.h"
#include <glm/mat4x4.hpp>
#include <glm/vec4.hpp>

#include "vk_camera.h"
#include "vk_comp.h"
#include "vk_mesh.h"
#include "vk_type.h"

constexpr int FRAME_OVERLAP = 2;

struct frame {
    VkFence fence;
    VkSemaphore present_sem;
    VkCommandPool cmd_pool;
    VkCommandBuffer cmd_buffer;
};

struct immed_context {
    VkFence fence;
    VkCommandPool cmd_pool;
    VkCommandBuffer cmd_buffer;
};

struct push_constants {
    glm::vec4 dummy;
    glm::mat4 render_mat;
};

struct render_mat {
    glm::mat4 view;
    glm::mat4 proj;
    glm::mat4 model;
};

struct camera_data {
    glm::vec3 pos;
    float fov;
    glm::vec3 dir;
    float width;
    glm::vec3 left;
    float height;
};

struct cloud_data {
    float type;
    float freq;
    float ambient;
    float sigma_a;
    float sigma_s;
    float step;
    int max_steps;
    float cutoff;
    glm::vec3 sun_color;
    float density;
    glm::vec3 sky_color;
};

class vk_engine
{
public:
    // data used every frame
    vk_camera _vk_camera;
    float u_time = 0.f;

    uint32_t _frame_index = 1;
    cloud_data _cloud_data;

    camera_data _camera_data;
    VkDevice _device;
    struct SDL_Window *_window = nullptr;

    frame _frames[FRAME_OVERLAP];

    std::vector<std::function<void(VkCommandBuffer)>> cs_draw;
    std::vector<VkImage> _swapchain_imgs;
    std::vector<VkSemaphore> sumbit_sem;

    VkSwapchainKHR _swapchain;
    allocated_img _copytarget;
    allocated_img _target;
    uint64_t _last_frame = 0;
    uint32_t _img_index;
    uint32_t _family_index = 0;

    VkFormat _format = {VK_FORMAT_R16G16B16A16_SFLOAT};
    VkFormat _present_format = {VK_FORMAT_B8G8R8A8_SRGB};
    VkColorSpaceKHR _colorspace = {VK_COLOR_SPACE_SRGB_NONLINEAR_KHR};
    allocated_img _depth_img;
    VkQueue _queue;
    VmaAllocator _allocator;

    bool cloud_ui = true;
    comp_allocator _comp_allocator;
    VkExtent2D _window_extent = {1280, 800};
    VkExtent2D _resolution = {320, 200};

    VkPipeline _gfx_pipeline;
    VkPipelineLayout _gfx_pipeline_layout;

    VkPipeline _mesh_pipeline;
    VkPipelineLayout _mesh_pipeline_layout;

    VkInstance _instance;
    VkDebugUtilsMessengerEXT _debug_utils_messenger;
    VkPhysicalDevice _physical_device;
    VkSurfaceKHR _surface;
    std::vector<VkImageView> _swapchain_img_views;

    VkSampler _sampler;
    VkDeviceSize _min_buffer_alignment;

    VkDescriptorPool _desc_pool;
    VkDescriptorSetLayout _render_mat_layout;
    VkDescriptorSet _render_mat_set;
    allocated_buffer _render_mat_buffer;

    VkDescriptorSetLayout _vertex_layout;
    VkDescriptorSetLayout _meshlet_layout;
    VkDescriptorSetLayout _texture_layout;

    std::vector<node> _nodes;
    std::vector<mesh> _meshes;

    VkShaderModule _vert;
    VkShaderModule _frag;
    VkShaderModule _mesh;
    VkShaderModule _pixel;

    immed_context _immed_context;

    void immediate_draw(std::function<void(VkCommandBuffer cmd)> &&fs,
                        VkQueue queue);

    void init();
    void cleanup();
    void draw();
    void run();

private:
    VmaVulkanFunctions vma_vulkan_func;

    constexpr static VkClearValue clear_value = {{{1.f, 1.f, 1.f}}};

    void device_init();
    void vma_init();
    void swapchain_init();
    void cmd_init();
    void sync_init();

    void desc_init();
    VkShaderModule load_shader_module(const char *file);
    void gfx_init();
    void mesh_init();

    void imgui_init();

    void load_meshes();
    void upload_buffer(size_t size, void *src, VkBuffer buffer);
    void upload_meshes(mesh *meshes, size_t size);
    void upload_textures(mesh *meshes, size_t size);

    void comp_init();
    void cloudtex_shader_init();
    void weather_shader_init();
    void cloud_shader_init();

    void draw_imgui();
    void draw_comp(frame *frame);
    void draw_gfx(frame *frame);
    void draw_mesh(frame *frame);

    inline frame *get_current_frame()
    {
        _frame_index = !_frame_index;
        return &_frames[_frame_index];
    };

    void create_buffer(VkDeviceSize size, VkBufferUsageFlags usage,
                       VmaAllocationCreateFlags flags,
                       allocated_buffer *buffer);

    void create_staging_buffer(VkDeviceSize size, VkBufferUsageFlags usage,
                               VmaAllocationCreateFlags flags,
                               allocated_buffer *buffer);

    void create_img(VkFormat format, VkExtent3D extent,
                    VkImageAspectFlags aspect, VkImageUsageFlags usage,
                    VmaAllocationCreateFlags flags, allocated_img *img);

    size_t pad_uniform_buffer_size(size_t original_size);
};
