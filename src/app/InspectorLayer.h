#pragma once

#include "../inspector/NodeInfo.h"
#include "../inspector/SceneTreePanel.h"

#include <vsg/core/ref_ptr.h>
#include <vsg/nodes/Node.h>

namespace inspector
{
    class InspectorLayer
    {
    public:
        explicit InspectorLayer(vsg::ref_ptr<vsg::Node> rootNode);

        void setRootNode(vsg::ref_ptr<vsg::Node> rootNode);
        void drawImGui(uint64_t frameIndex = 0);

    private:
        vsg::ref_ptr<vsg::Node> rootNode_;
        SceneSnapshot snapshot_{};
        SceneTreePanel panel_{};
    };
} // namespace inspector
