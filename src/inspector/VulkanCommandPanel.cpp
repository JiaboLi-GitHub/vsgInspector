#include "VulkanCommandPanel.h"

#if VSGINSPECTOR_HAS_IMGUI
#include <vsgImGui/imgui.h>
#endif

#include <cstdio>

namespace inspector
{
    uintptr_t VulkanCommandPanel::selectedAddress() const
    {
        return selectedAddress_;
    }

#if !VSGINSPECTOR_HAS_IMGUI

    void VulkanCommandPanel::draw(const CommandSnapshot& snapshot, const NodeSelectCallback& onSelect)
    {
        (void)snapshot;
        (void)onSelect;
    }

#else

    namespace
    {
        ImVec4 categoryColor(CommandInfo::Category category)
        {
            switch (category)
            {
            case CommandInfo::Category::CommandBuffer:
                return ImVec4(1.0f, 1.0f, 1.0f, 1.0f); // white
            case CommandInfo::Category::RenderPass:
                return ImVec4(0.4f, 0.6f, 1.0f, 1.0f); // blue
            case CommandInfo::Category::Viewport:
                return ImVec4(0.4f, 0.8f, 0.8f, 1.0f); // cyan
            case CommandInfo::Category::Pipeline:
                return ImVec4(0.9f, 0.85f, 0.3f, 1.0f); // yellow
            case CommandInfo::Category::Descriptor:
                return ImVec4(0.9f, 0.65f, 0.3f, 1.0f); // orange
            case CommandInfo::Category::VertexInput:
                return ImVec4(0.65f, 0.65f, 0.65f, 1.0f); // gray
            case CommandInfo::Category::PushConstants:
                return ImVec4(0.8f, 0.4f, 0.8f, 1.0f); // magenta
            case CommandInfo::Category::Draw:
                return ImVec4(0.4f, 0.9f, 0.4f, 1.0f); // green
            default:
                return ImVec4(0.7f, 0.7f, 0.7f, 1.0f); // light gray
            }
        }

        const char* categoryLabel(CommandInfo::Category category)
        {
            switch (category)
            {
            case CommandInfo::Category::CommandBuffer:
                return "CmdBuf";
            case CommandInfo::Category::RenderPass:
                return "RenderPass";
            case CommandInfo::Category::Viewport:
                return "Viewport";
            case CommandInfo::Category::Pipeline:
                return "Pipeline";
            case CommandInfo::Category::Descriptor:
                return "Descriptor";
            case CommandInfo::Category::VertexInput:
                return "VtxInput";
            case CommandInfo::Category::PushConstants:
                return "PushConst";
            case CommandInfo::Category::Draw:
                return "Draw";
            default:
                return "Other";
            }
        }
    } // namespace

    void VulkanCommandPanel::draw(const CommandSnapshot& snapshot, const NodeSelectCallback& onSelect)
    {
        if (snapshot.commands.empty())
        {
            ImGui::TextUnformatted("No Vulkan commands captured.");
            ImGui::TextUnformatted("Call setCommandGraph() to provide a CommandGraph.");
            return;
        }

        // ── Legend ──────────────────────────────────────────────────────
        if (ImGui::TreeNode("Legend"))
        {
            const CommandInfo::Category categories[] = {
                CommandInfo::Category::CommandBuffer,
                CommandInfo::Category::RenderPass,
                CommandInfo::Category::Viewport,
                CommandInfo::Category::Pipeline,
                CommandInfo::Category::Descriptor,
                CommandInfo::Category::VertexInput,
                CommandInfo::Category::PushConstants,
                CommandInfo::Category::Draw};

            for (auto cat : categories)
            {
                ImGui::TextColored(categoryColor(cat), "[%s]", categoryLabel(cat));
                ImGui::SameLine();
            }
            ImGui::NewLine();
            ImGui::TreePop();
            ImGui::Separator();
        }

        // ── Statistics ──────────────────────────────────────────────────
        int drawCallCount = 0;
        for (const auto& cmd : snapshot.commands)
        {
            if (cmd.category == CommandInfo::Category::Draw)
            {
                ++drawCallCount;
            }
        }
        ImGui::Text("Total: %d commands,  Draw calls: %d",
                     static_cast<int>(snapshot.commands.size()), drawCallCount);
        ImGui::Separator();

        // ── Command list ────────────────────────────────────────────────
        ImGui::BeginChild("VulkanCmdList", ImVec2(0.0f, 0.0f), true,
                          ImGuiWindowFlags_HorizontalScrollbar);

        const float indentStep = 16.0f;

        for (int i = 0; i < static_cast<int>(snapshot.commands.size()); ++i)
        {
            const auto& cmd = snapshot.commands[i];
            const float indent = static_cast<float>(cmd.depth) * indentStep;

            if (indent > 0.0f)
            {
                ImGui::Indent(indent);
            }

            ImGui::PushID(i);

            ImVec4 color = categoryColor(cmd.category);
            ImGui::PushStyleColor(ImGuiCol_Text, color);

            char label[512] = {};
            if (cmd.params.empty())
            {
                std::snprintf(label, sizeof(label), "%s", cmd.vulkanCall.c_str());
            }
            else
            {
                std::snprintf(label, sizeof(label), "%s (%s)", cmd.vulkanCall.c_str(), cmd.params.c_str());
            }

            bool selected = (selectedAddress_ != 0 && selectedAddress_ == cmd.nodeAddress);
            if (ImGui::Selectable(label, selected))
            {
                selectedAddress_ = cmd.nodeAddress;
                if (onSelect)
                {
                    onSelect(cmd.nodeAddress);
                }
            }

            // Tooltip with source node info.
            if (ImGui::IsItemHovered())
            {
                ImGui::BeginTooltip();
                ImGui::Text("VSG Node: %s", cmd.nodeClassName.c_str());
                char addrText[32] = {};
                std::snprintf(addrText, sizeof(addrText), "0x%zx", static_cast<size_t>(cmd.nodeAddress));
                ImGui::Text("Address:  %s", addrText);
                ImGui::EndTooltip();
            }

            ImGui::PopStyleColor();
            ImGui::PopID();

            if (indent > 0.0f)
            {
                ImGui::Unindent(indent);
            }
        }

        ImGui::EndChild();
    }

#endif // VSGINSPECTOR_HAS_IMGUI
} // namespace inspector
