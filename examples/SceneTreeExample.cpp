// vsgInspector integration: include inspector facade.
#include <app/InspectorLayer.h>

#include <vsg/all.h>
#include <vsgImGui/RenderImGui.h>
#include <vsgImGui/SendEventsToImGui.h>

#include <cstdint>
#include <iostream>
#include <memory>

int main(int argc, char** argv)
{
    (void)argc;
    (void)argv;

    auto options = vsg::Options::create();
    auto windowTraits = vsg::WindowTraits::create();
    windowTraits->windowTitle = "vsgInspector Scene Tree Example";
    windowTraits->width = 1280;
    windowTraits->height = 720;
    windowTraits->debugLayer = false;

    auto viewer = vsg::Viewer::create();
    auto window = vsg::Window::create(windowTraits);
    if (!window)
    {
        std::cerr << "Failed to create VSG window." << std::endl;
        return 1;
    }

    viewer->addWindow(window);
    viewer->addEventHandler(vsgImGui::SendEventsToImGui::create());
    viewer->addEventHandler(vsg::CloseHandler::create(viewer));

    auto root = vsg::Group::create();
    root->setValue("name", std::string("SceneRoot"));

    auto branchA = vsg::Group::create();
    branchA->setValue("name", std::string("BranchA"));

    auto branchB = vsg::StateGroup::create();
    branchB->setValue("name", std::string("BranchB_StateGroup"));

    auto leaf = vsg::MatrixTransform::create();
    leaf->setValue("name", std::string("Leaf_MatrixTransform"));
    leaf->matrix = vsg::translate(0.0, 0.0, 0.0);

    auto builder = vsg::Builder::create();
    vsg::GeometryInfo geometryInfo;
    geometryInfo.position.set(-0.5f, -0.5f, -0.5f);
    geometryInfo.dx.set(1.0f, 0.0f, 0.0f);
    geometryInfo.dy.set(0.0f, 1.0f, 0.0f);
    geometryInfo.dz.set(0.0f, 0.0f, 1.0f);

    vsg::StateInfo stateInfo;
    stateInfo.lighting = true;

    auto cube = builder->createBox(geometryInfo, stateInfo);
    cube->setValue("name", std::string("Cube"));
    leaf->addChild(cube);

    branchB->addChild(leaf);
    root->addChild(branchA);
    root->addChild(branchB);

    // vsgInspector integration begin:
    // 1) Build inspector layer from live scene root.
    auto inspectorLayer = std::make_shared<inspector::InspectorLayer>(root);
    auto frameIndex = std::make_shared<std::uint64_t>(0);

    // 2) Drive inspector UI every frame in ImGui callback.
    auto gui = vsgImGui::RenderImGui::create(window, [inspectorLayer, frameIndex]() -> bool {
        ImGui::SetNextWindowPos(ImVec2(20.0f, 20.0f), ImGuiCond_Always);
        ImGui::SetNextWindowSize(ImVec2(420.0f, 520.0f), ImGuiCond_FirstUseEver);
        ImGui::Begin("vsgInspector", nullptr, ImGuiWindowFlags_NoMove);
        inspectorLayer->drawImGui((*frameIndex)++);
        ImGui::End();
        return true;
    });
    // vsgInspector integration end.

    auto renderGraph = vsg::RenderGraph::create(window);
    auto lookAt = vsg::LookAt::create(vsg::dvec3(2.5, 2.5, 2.5), vsg::dvec3(0.0, 0.0, 0.0), vsg::dvec3(0.0, 0.0, 1.0));
    auto perspective = vsg::Perspective::create(45.0, static_cast<double>(windowTraits->width) / static_cast<double>(windowTraits->height), 0.1, 100.0);
    auto camera = vsg::Camera::create(
        perspective,
        lookAt,
        vsg::ViewportState::create(window->extent2D()));

    auto view = vsg::View::create(camera, root);
    renderGraph->addChild(view);
    renderGraph->addChild(gui);

    auto commandGraph = vsg::CommandGraph::create(window, renderGraph);
    viewer->addEventHandler(vsg::Trackball::create(camera));
    viewer->assignRecordAndSubmitTaskAndPresentation({commandGraph});
    viewer->compile();

    // vsgInspector: pass compiled CommandGraph so the Vulkan Commands tab can display it.
    inspectorLayer->setCommandGraph(commandGraph);

    while (viewer->advanceToNextFrame())
    {
        viewer->handleEvents();
        viewer->update();
        viewer->recordAndSubmit();
        viewer->present();
    }

    return 0;
}
