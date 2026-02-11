#pragma once

#include "../inspector/CommandInfo.h"
#include "../inspector/NodeInfo.h"
#include "../inspector/SceneTreePanel.h"
#include "../inspector/VulkanCommandPanel.h"

#include <vsg/core/ref_ptr.h>
#include <vsg/nodes/Node.h>

namespace inspector
{
    class InspectorLayer
    {
    public:
        explicit InspectorLayer(vsg::ref_ptr<vsg::Node> rootNode);

        void setRootNode(vsg::ref_ptr<vsg::Node> rootNode);
        void setCommandGraph(vsg::ref_ptr<vsg::Node> commandGraph);
        void drawImGui(uint64_t frameIndex = 0);

    private:
        vsg::ref_ptr<vsg::Node> rootNode_;
        vsg::ref_ptr<vsg::Node> commandGraphNode_;

        SceneSnapshot snapshot_{};
        SceneTreePanel panel_{};

        CommandSnapshot commandSnapshot_{};
        VulkanCommandPanel commandPanel_{};
    };
} // namespace inspector
