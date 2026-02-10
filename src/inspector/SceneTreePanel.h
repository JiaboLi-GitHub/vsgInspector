#pragma once

#include "NodeInfo.h"

#include <cstdint>
#include <functional>

namespace inspector
{
    class SceneTreePanel
    {
    public:
        using DetailDrawer = std::function<void(const NodeInfo&)>;

        void draw(const SceneSnapshot& snapshot, const DetailDrawer& detailDrawer = {});
        [[nodiscard]] uintptr_t selectedAddress() const;

    private:
        void drawNodeRecursive(const NodeInfo& node);
        static const NodeInfo* findByAddress(const SceneSnapshot& snapshot, uintptr_t address);
        static const NodeInfo* findByAddress(const NodeInfo& root, uintptr_t address);

        uintptr_t selectedAddress_ = 0;
        const NodeInfo* selectedNode_ = nullptr;
    };
} // namespace inspector
