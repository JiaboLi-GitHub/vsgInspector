#pragma once

#include "NodeInfo.h"

#include <cstdint>

namespace inspector
{
    class SceneTreePanel
    {
    public:
        void draw(const SceneSnapshot& snapshot);

    private:
        void drawNodeRecursive(const NodeInfo& node);
        static const NodeInfo* findByAddress(const SceneSnapshot& snapshot, uintptr_t address);
        static const NodeInfo* findByAddress(const NodeInfo& root, uintptr_t address);

        uintptr_t selectedAddress_ = 0;
        const NodeInfo* selectedNode_ = nullptr;
    };
} // namespace inspector
