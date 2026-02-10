#include "InspectorLayer.h"

#include "../inspector/InspectorVisitor.h"

#include <utility>

namespace inspector
{
    InspectorLayer::InspectorLayer(vsg::ref_ptr<vsg::Node> rootNode) :
        rootNode_(std::move(rootNode))
    {
    }

    void InspectorLayer::setRootNode(vsg::ref_ptr<vsg::Node> rootNode)
    {
        rootNode_ = std::move(rootNode);
    }

    void InspectorLayer::drawImGui(uint64_t frameIndex)
    {
        if (rootNode_)
        {
            snapshot_ = InspectorVisitor::build(*rootNode_, frameIndex);
        }
        else
        {
            snapshot_.roots.clear();
            snapshot_.frameIndex = frameIndex;
        }

        panel_.draw(snapshot_);
    }
} // namespace inspector
