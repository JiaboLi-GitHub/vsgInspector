#include "CommandCollectorVisitor.h"

#include <vsg/all.h>

#include <string>

namespace inspector
{
    CommandSnapshot CommandCollectorVisitor::build(vsg::Node& commandGraph, uint64_t frameIndex)
    {
        CommandCollectorVisitor visitor;
        visitor.snapshot_.frameIndex = frameIndex;
        commandGraph.accept(visitor);
        return visitor.snapshot_;
    }

    void CommandCollectorVisitor::apply(vsg::Node& node)
    {
        processCommandNode(node);
        node.traverse(*this);
    }

    void CommandCollectorVisitor::apply(vsg::Group& group)
    {
        const std::string cn = group.className();

        if (cn == "vsg::CommandGraph")
        {
            addCommand("vkBeginCommandBuffer", "", group, CommandInfo::Category::CommandBuffer);
            ++depth_;
            group.traverse(*this);
            --depth_;
            addCommand("vkEndCommandBuffer", "", group, CommandInfo::Category::CommandBuffer);
        }
        else if (cn == "vsg::RenderGraph")
        {
            std::string params;
            if (auto* rg = dynamic_cast<vsg::RenderGraph*>(&group))
            {
                if (!rg->clearValues.empty())
                {
                    params = std::to_string(rg->clearValues.size()) + " clearValue(s)";
                }
            }
            addCommand("vkCmdBeginRenderPass", params, group, CommandInfo::Category::RenderPass);
            ++depth_;
            group.traverse(*this);
            --depth_;
            addCommand("vkCmdEndRenderPass", "", group, CommandInfo::Category::RenderPass);
        }
        else if (cn == "vsg::View")
        {
            std::string params;
            if (auto* view = dynamic_cast<vsg::View*>(&group))
            {
                if (view->camera && view->camera->viewportState)
                {
                    auto& viewports = view->camera->viewportState->viewports;
                    if (!viewports.empty())
                    {
                        auto& vp = viewports.front();
                        params = std::to_string(static_cast<int>(vp.width)) + "x" +
                                 std::to_string(static_cast<int>(vp.height));
                    }
                }
            }
            addCommand("vkCmdSetViewport", params, group, CommandInfo::Category::Viewport);
            addCommand("vkCmdSetScissor", params, group, CommandInfo::Category::Viewport);
            ++depth_;
            group.traverse(*this);
            --depth_;
        }
        else
        {
            // Regular group (MatrixTransform, CullGroup, etc.) — just traverse.
            group.traverse(*this);
        }
    }

    void CommandCollectorVisitor::apply(vsg::StateGroup& stateGroup)
    {
        // First, process state commands (pipeline/descriptor bindings).
        for (auto& stateCommand : stateGroup.stateCommands)
        {
            if (stateCommand)
            {
                stateCommand->accept(*this);
            }
        }

        // Then traverse children (draw commands, sub-groups, etc.).
        stateGroup.traverse(*this);
    }

    void CommandCollectorVisitor::addCommand(const std::string& vulkanCall, const std::string& params,
                                             vsg::Object& source, CommandInfo::Category category)
    {
        snapshot_.commands.push_back(CommandInfo{
            vulkanCall,
            params,
            source.className(),
            reinterpret_cast<uintptr_t>(&source),
            depth_,
            category});
    }

    void CommandCollectorVisitor::processCommandNode(vsg::Node& node)
    {
        const std::string cn = node.className();

        // ── Pipeline binding ────────────────────────────────────────────
        if (cn == "vsg::BindGraphicsPipeline")
        {
            addCommand("vkCmdBindPipeline", "GRAPHICS", node, CommandInfo::Category::Pipeline);
            return;
        }
        if (cn == "vsg::BindComputePipeline")
        {
            addCommand("vkCmdBindPipeline", "COMPUTE", node, CommandInfo::Category::Pipeline);
            return;
        }

        // ── Descriptor sets ─────────────────────────────────────────────
        if (cn == "vsg::BindDescriptorSet")
        {
            std::string params;
            if (auto* bds = dynamic_cast<vsg::BindDescriptorSet*>(&node))
            {
                params = "set=" + std::to_string(bds->firstSet);
            }
            addCommand("vkCmdBindDescriptorSets", params, node, CommandInfo::Category::Descriptor);
            return;
        }
        if (cn == "vsg::BindDescriptorSets")
        {
            std::string params;
            if (auto* bds = dynamic_cast<vsg::BindDescriptorSets*>(&node))
            {
                params = "set=" + std::to_string(bds->firstSet) +
                         ", count=" + std::to_string(bds->descriptorSets.size());
            }
            addCommand("vkCmdBindDescriptorSets", params, node, CommandInfo::Category::Descriptor);
            return;
        }

        // ── Push constants ──────────────────────────────────────────────
        if (cn == "vsg::PushConstants")
        {
            std::string params;
            if (auto* pc = dynamic_cast<vsg::PushConstants*>(&node))
            {
                if (pc->data)
                {
                    params = std::to_string(pc->data->dataSize()) + " bytes";
                }
            }
            addCommand("vkCmdPushConstants", params, node, CommandInfo::Category::PushConstants);
            return;
        }

        // ── Vertex / index buffer binding ───────────────────────────────
        if (cn == "vsg::BindVertexBuffers")
        {
            std::string params;
            if (auto* bvb = dynamic_cast<vsg::BindVertexBuffers*>(&node))
            {
                params = std::to_string(bvb->arrays.size()) + " buffer(s)";
            }
            addCommand("vkCmdBindVertexBuffers", params, node, CommandInfo::Category::VertexInput);
            return;
        }
        if (cn == "vsg::BindIndexBuffer")
        {
            addCommand("vkCmdBindIndexBuffer", "", node, CommandInfo::Category::VertexInput);
            return;
        }

        // ── Draw commands ───────────────────────────────────────────────
        if (cn == "vsg::Draw")
        {
            std::string params;
            if (auto* d = dynamic_cast<vsg::Draw*>(&node))
            {
                params = std::to_string(d->vertexCount) + " vertices, " +
                         std::to_string(d->instanceCount) + " instance(s)";
            }
            addCommand("vkCmdDraw", params, node, CommandInfo::Category::Draw);
            return;
        }
        if (cn == "vsg::DrawIndexed")
        {
            std::string params;
            if (auto* di = dynamic_cast<vsg::DrawIndexed*>(&node))
            {
                params = std::to_string(di->indexCount) + " indices, " +
                         std::to_string(di->instanceCount) + " instance(s)";
            }
            addCommand("vkCmdDrawIndexed", params, node, CommandInfo::Category::Draw);
            return;
        }

        // ── Combined vertex + draw (VertexDraw) ─────────────────────────
        if (cn == "vsg::VertexDraw")
        {
            std::string bufParams;
            std::string drawParams;
            if (auto* vd = dynamic_cast<vsg::VertexDraw*>(&node))
            {
                bufParams = std::to_string(vd->arrays.size()) + " buffer(s)";
                drawParams = std::to_string(vd->vertexCount) + " vertices, " +
                             std::to_string(vd->instanceCount) + " instance(s)";
            }
            addCommand("vkCmdBindVertexBuffers", bufParams, node, CommandInfo::Category::VertexInput);
            addCommand("vkCmdDraw", drawParams, node, CommandInfo::Category::Draw);
            return;
        }

        // ── Combined vertex + index + draw (VertexIndexDraw) ────────────
        if (cn == "vsg::VertexIndexDraw")
        {
            std::string bufParams;
            std::string drawParams;
            if (auto* vid = dynamic_cast<vsg::VertexIndexDraw*>(&node))
            {
                bufParams = std::to_string(vid->arrays.size()) + " buffer(s)";
                drawParams = std::to_string(vid->indexCount) + " indices, " +
                             std::to_string(vid->instanceCount) + " instance(s)";
            }
            addCommand("vkCmdBindVertexBuffers", bufParams, node, CommandInfo::Category::VertexInput);
            addCommand("vkCmdBindIndexBuffer", "", node, CommandInfo::Category::VertexInput);
            addCommand("vkCmdDrawIndexed", drawParams, node, CommandInfo::Category::Draw);
            return;
        }

        // ── Compute dispatch ────────────────────────────────────────────
        if (cn == "vsg::Dispatch")
        {
            addCommand("vkCmdDispatch", "", node, CommandInfo::Category::Draw);
            return;
        }

        // Unrecognised node — silently skip (traverse continues in apply).
    }
} // namespace inspector
