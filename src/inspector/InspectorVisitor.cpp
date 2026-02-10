#include "InspectorVisitor.h"

namespace inspector
{
    SceneSnapshot InspectorVisitor::build(vsg::Object& root, uint64_t frameIndex)
    {
        InspectorVisitor visitor;
        visitor.snapshot_.frameIndex = frameIndex;
        visitor.childStack_.push_back(&visitor.snapshot_.roots);
        root.accept(visitor);
        visitor.childStack_.pop_back();
        return visitor.snapshot_;
    }

    void InspectorVisitor::apply(vsg::Object& object)
    {
        beginCapture(object);
        endCapture();
    }

    void InspectorVisitor::apply(vsg::Node& node)
    {
        beginCapture(node);
        node.traverse(*this);
        endCapture();
    }

    void InspectorVisitor::apply(vsg::StateGroup& stateGroup)
    {
        beginCapture(stateGroup);
        stateGroup.traverse(*this);
        endCapture();
    }

    std::string InspectorVisitor::readName(const vsg::Object& object)
    {
        std::string nodeName;
        if (object.getValue("name", nodeName) && !nodeName.empty())
        {
            return nodeName;
        }
        return "<unnamed>";
    }

    std::string InspectorVisitor::makeDisplayName(const vsg::Object& object)
    {
        const std::string className = object.className();
        return className + " : " + readName(object);
    }

    NodeInfo& InspectorVisitor::beginCapture(vsg::Object& object)
    {
        auto* currentChildren = childStack_.back();
        currentChildren->push_back(NodeInfo{
            object.className(),
            makeDisplayName(object),
            reinterpret_cast<uintptr_t>(&object),
            {}});

        NodeInfo& inserted = currentChildren->back();
        childStack_.push_back(&inserted.children);
        return inserted;
    }

    void InspectorVisitor::endCapture()
    {
        childStack_.pop_back();
    }
} // namespace inspector
