#include "InspectorLayer.h"

#include "../inspector/InspectorVisitor.h"

#if VSGINSPECTOR_HAS_IMGUI
#include <vsgImGui/imgui.h>
#endif

#include <vsg/core/Object.h>
#include <vsg/core/Visitor.h>
#include <vsg/nodes/MatrixTransform.h>
#include <vsg/nodes/StateGroup.h>

#include <algorithm>
#include <utility>

namespace inspector
{
    namespace
    {
        class AddressLookupVisitor : public vsg::Visitor
        {
        public:
            explicit AddressLookupVisitor(uintptr_t targetAddress) :
                targetAddress_(targetAddress)
            {
            }

            void apply(vsg::Object& object) override
            {
                match(object);
            }

            void apply(vsg::Node& node) override
            {
                if (match(node))
                {
                    return;
                }
                node.traverse(*this);
            }

            void apply(vsg::StateGroup& stateGroup) override
            {
                if (match(stateGroup))
                {
                    return;
                }
                stateGroup.traverse(*this);
            }

            vsg::ref_ptr<vsg::Object> result;

        private:
            bool match(vsg::Object& object)
            {
                if (result)
                {
                    return true;
                }

                if (reinterpret_cast<uintptr_t>(&object) == targetAddress_)
                {
                    result = &object;
                    return true;
                }

                return false;
            }

            uintptr_t targetAddress_ = 0;
        };
    } // namespace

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

#if !VSGINSPECTOR_HAS_IMGUI
        panel_.draw(snapshot_);
#else
        panel_.draw(snapshot_, [this](const NodeInfo& selectedNode) {
            if (!rootNode_)
            {
                return;
            }

            AddressLookupVisitor lookup(selectedNode.address);
            rootNode_->accept(lookup);
            if (!lookup.result)
            {
                return;
            }

            auto matrixTransform = lookup.result.cast<vsg::MatrixTransform>();
            if (!matrixTransform)
            {
                ImGui::TextUnformatted("Transform Editor: MatrixTransform only.");
                return;
            }

            ImGui::TextUnformatted("Transform Editor");
            ImGui::TextUnformatted("Live editing MatrixTransform translation");

            float translation[3] = {
                static_cast<float>(matrixTransform->matrix[3][0]),
                static_cast<float>(matrixTransform->matrix[3][1]),
                static_cast<float>(matrixTransform->matrix[3][2])};

            if (transformEditor_.selectedAddress != selectedNode.address)
            {
                transformEditor_.selectedAddress = selectedNode.address;
                transformEditor_.baseline[0] = translation[0];
                transformEditor_.baseline[1] = translation[1];
                transformEditor_.baseline[2] = translation[2];
            }

            ImGui::DragFloat("Step", &transformEditor_.dragStep, 0.001f, 0.001f, 5.0f, "%.3f");
            ImGui::Checkbox("Limit range", &transformEditor_.limitEnabled);

            if (transformEditor_.limitEnabled)
            {
                ImGui::DragFloat("Min", &transformEditor_.minValue, 0.05f, -10000.0f, 10000.0f, "%.3f");
                ImGui::DragFloat("Max", &transformEditor_.maxValue, 0.05f, -10000.0f, 10000.0f, "%.3f");
                if (transformEditor_.minValue > transformEditor_.maxValue)
                {
                    std::swap(transformEditor_.minValue, transformEditor_.maxValue);
                }
            }

            const bool changed = transformEditor_.limitEnabled
                                     ? ImGui::DragFloat3(
                                           "Translate",
                                           translation,
                                           transformEditor_.dragStep,
                                           transformEditor_.minValue,
                                           transformEditor_.maxValue,
                                           "%.3f",
                                           ImGuiSliderFlags_AlwaysClamp)
                                     : ImGui::DragFloat3("Translate", translation, transformEditor_.dragStep);

            if (changed)
            {
                matrixTransform->matrix[3][0] = translation[0];
                matrixTransform->matrix[3][1] = translation[1];
                matrixTransform->matrix[3][2] = translation[2];
            }

            if (ImGui::Button("Reset Translation"))
            {
                matrixTransform->matrix[3][0] = transformEditor_.baseline[0];
                matrixTransform->matrix[3][1] = transformEditor_.baseline[1];
                matrixTransform->matrix[3][2] = transformEditor_.baseline[2];
            }

            ImGui::SameLine();
            if (ImGui::Button("Set Baseline"))
            {
                transformEditor_.baseline[0] = static_cast<float>(matrixTransform->matrix[3][0]);
                transformEditor_.baseline[1] = static_cast<float>(matrixTransform->matrix[3][1]);
                transformEditor_.baseline[2] = static_cast<float>(matrixTransform->matrix[3][2]);
            }
        });
#endif
    }
} // namespace inspector
