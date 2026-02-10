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

        struct TransformEditorState
        {
            uintptr_t selectedAddress = 0;
            float baseline[3] = {0.0f, 0.0f, 0.0f};
            float dragStep = 0.05f;
            bool limitEnabled = false;
            float minValue = -10.0f;
            float maxValue = 10.0f;
        };

        TransformEditorState transformEditor_{};
    };
} // namespace inspector
