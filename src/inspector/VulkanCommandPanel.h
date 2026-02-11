#pragma once

#include "CommandInfo.h"

#include <cstdint>
#include <functional>

namespace inspector
{
    class VulkanCommandPanel
    {
    public:
        using NodeSelectCallback = std::function<void(uintptr_t nodeAddress)>;

        void draw(const CommandSnapshot& snapshot, const NodeSelectCallback& onSelect = {});
        [[nodiscard]] uintptr_t selectedAddress() const;

    private:
        uintptr_t selectedAddress_ = 0;
    };
} // namespace inspector
