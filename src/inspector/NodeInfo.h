#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace inspector
{
    struct NodeInfo
    {
        std::string className;
        std::string displayName;
        uintptr_t address = 0;
        std::vector<NodeInfo> children;
    };

    struct SceneSnapshot
    {
        std::vector<NodeInfo> roots;
        uint64_t frameIndex = 0;
    };
} // namespace inspector
