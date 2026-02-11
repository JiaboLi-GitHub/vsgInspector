#pragma once

#include "CommandInfo.h"

#include <vsg/core/Visitor.h>
#include <vsg/nodes/Group.h>
#include <vsg/nodes/Node.h>
#include <vsg/nodes/StateGroup.h>

namespace inspector
{
    class CommandCollectorVisitor : public vsg::Visitor
    {
    public:
        CommandCollectorVisitor() = default;

        static CommandSnapshot build(vsg::Node& commandGraph, uint64_t frameIndex = 0);

        void apply(vsg::Node& node) override;
        void apply(vsg::Group& group) override;
        void apply(vsg::StateGroup& stateGroup) override;

    private:
        void addCommand(const std::string& vulkanCall, const std::string& params,
                        vsg::Object& source, CommandInfo::Category category);

        void processCommandNode(vsg::Node& node);

        CommandSnapshot snapshot_{};
        int depth_ = 0;
    };
} // namespace inspector
