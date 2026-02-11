#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace inspector
{
    struct CommandInfo
    {
        enum class Category
        {
            CommandBuffer,
            RenderPass,
            Viewport,
            Pipeline,
            Descriptor,
            VertexInput,
            PushConstants,
            Draw,
            Other
        };

        std::string vulkanCall;
        std::string params;
        std::string nodeClassName;
        uintptr_t nodeAddress = 0;
        int depth = 0;
        Category category = Category::Other;
    };

    struct CommandSnapshot
    {
        std::vector<CommandInfo> commands;
        uint64_t frameIndex = 0;
    };
} // namespace inspector
