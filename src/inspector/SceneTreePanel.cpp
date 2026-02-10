#include "SceneTreePanel.h"

#if VSGINSPECTOR_HAS_IMGUI
#include <vsgImGui/imgui.h>
#endif

#include <cstdio>

namespace inspector
{
    uintptr_t SceneTreePanel::selectedAddress() const
    {
        return selectedAddress_;
    }

    void SceneTreePanel::draw(const SceneSnapshot& snapshot, const DetailDrawer& detailDrawer)
    {
#if !VSGINSPECTOR_HAS_IMGUI
        (void)snapshot;
        return;
#else
        if (selectedAddress_ != 0)
        {
            selectedNode_ = findByAddress(snapshot, selectedAddress_);
            if (!selectedNode_)
            {
                selectedAddress_ = 0;
            }
        }
        else
        {
            selectedNode_ = nullptr;
        }

        const float totalWidth = ImGui::GetContentRegionAvail().x;
        const float leftWidth = totalWidth * 0.55f;
        const float rightWidth = totalWidth - leftWidth - ImGui::GetStyle().ItemSpacing.x;

        ImGui::BeginChild("SceneTree", ImVec2(leftWidth, 0.0f), true);
        for (const auto& root : snapshot.roots)
        {
            drawNodeRecursive(root);
        }
        ImGui::EndChild();

        ImGui::SameLine();

        ImGui::BeginChild("NodeDetail", ImVec2(rightWidth, 0.0f), true);
        if (selectedNode_)
        {
            ImGui::TextUnformatted("Node Detail");
            ImGui::Separator();
            ImGui::Text("Class: %s", selectedNode_->className.c_str());
            ImGui::Text("Name: %s", selectedNode_->displayName.c_str());

            char addressText[32] = {};
            std::snprintf(addressText, sizeof(addressText), "0x%zx", static_cast<size_t>(selectedNode_->address));
            ImGui::Text("Address: %s", addressText);
            ImGui::Text("Children: %d", static_cast<int>(selectedNode_->children.size()));

            if (detailDrawer)
            {
                ImGui::Separator();
                detailDrawer(*selectedNode_);
            }
        }
        else
        {
            ImGui::TextUnformatted("Select a node to inspect details.");
        }
        ImGui::EndChild();
#endif
    }

    void SceneTreePanel::drawNodeRecursive(const NodeInfo& node)
    {
#if !VSGINSPECTOR_HAS_IMGUI
        (void)node;
        return;
#else
        ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_OpenOnArrow | ImGuiTreeNodeFlags_OpenOnDoubleClick;
        if (node.children.empty())
        {
            flags |= ImGuiTreeNodeFlags_Leaf;
        }
        if (selectedAddress_ == node.address)
        {
            flags |= ImGuiTreeNodeFlags_Selected;
        }

        const bool isOpen = ImGui::TreeNodeEx(reinterpret_cast<void*>(node.address), flags, "%s", node.displayName.c_str());
        if (ImGui::IsItemClicked())
        {
            selectedAddress_ = node.address;
            selectedNode_ = &node;
        }

        if (isOpen)
        {
            for (const auto& child : node.children)
            {
                drawNodeRecursive(child);
            }
            ImGui::TreePop();
        }
#endif
    }

    const NodeInfo* SceneTreePanel::findByAddress(const SceneSnapshot& snapshot, uintptr_t address)
    {
        for (const auto& root : snapshot.roots)
        {
            if (const NodeInfo* found = findByAddress(root, address))
            {
                return found;
            }
        }
        return nullptr;
    }

    const NodeInfo* SceneTreePanel::findByAddress(const NodeInfo& root, uintptr_t address)
    {
        if (root.address == address)
        {
            return &root;
        }

        for (const auto& child : root.children)
        {
            if (const NodeInfo* found = findByAddress(child, address))
            {
                return found;
            }
        }
        return nullptr;
    }
} // namespace inspector
