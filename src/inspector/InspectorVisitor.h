#pragma once

#include "NodeInfo.h"

#include <vsg/core/Object.h>
#include <vsg/core/Visitor.h>
#include <vsg/nodes/Node.h>
#include <vsg/nodes/StateGroup.h>

#include <vector>

namespace inspector
{
    class InspectorVisitor : public vsg::Visitor
    {
    public:
        InspectorVisitor() = default;

        static SceneSnapshot build(vsg::Object& root, uint64_t frameIndex = 0);

        void apply(vsg::Object& object) override;
        void apply(vsg::Node& node) override;
        void apply(vsg::StateGroup& stateGroup) override;

    private:
        static std::string readName(const vsg::Object& object);
        static std::string makeDisplayName(const vsg::Object& object);

        NodeInfo& beginCapture(vsg::Object& object);
        void endCapture();

        SceneSnapshot snapshot_{};
        std::vector<std::vector<NodeInfo>*> childStack_{};
    };
} // namespace inspector
