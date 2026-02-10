# vsgInspector

`vsgInspector` 是一个基于 VulkanSceneGraph (VSG) + vsgImGui 的场景调试工具原型，当前已实现“场景树只读检查”能力。

## 当前功能

- 基于 `vsg::Visitor` 的场景树采集器（只读）
  - 重写 `apply(vsg::Object&)`
  - 重写 `apply(vsg::Node&)`
  - 重写 `apply(vsg::StateGroup&)`
- 提取节点信息
  - `className()`
  - `name`（无名节点回退为 `<unnamed>`）
  - 节点地址（用于选中与详情显示）
- ImGui 场景树面板
  - 左侧递归树展示
  - 右侧节点详情展示（类名、名称、地址、子节点数量）
- 示例程序
  - 提供可运行示例 `vsgInspectorSceneTreeExample`
  - 示例中包含可视立方体和相机，便于验证场景树与 UI 联动

## 项目结构

```text
src/
  app/
    InspectorLayer.h/.cpp
  inspector/
    NodeInfo.h
    InspectorVisitor.h/.cpp
    SceneTreePanel.h/.cpp
examples/
  SceneTreeExample.cpp
CMakeLists.txt
```

## 依赖

- C++17
- CMake >= 3.20
- Vulkan SDK
- VSG
- vsgImGui（推荐）或 imgui（兼容路径）

## 构建（Windows / Visual Studio）

```powershell
cmake -S . -B build
cmake --build build --config Debug
```

如果要单独构建示例：

```powershell
cmake --build build --config Debug --target vsgInspectorSceneTreeExample
```

## 运行示例

```powershell
.\build\Debug\vsgInspectorSceneTreeExample.exe
```

运行后会出现：

- 3D 视图（含立方体）
- ImGui 窗口 `vsgInspector`，可查看并点击场景树节点

## 说明

- 当前版本仅实现“显示/检查”能力，遵循只读策略，不对 VSG 场景节点执行写操作。
- 后续可扩展：
  - 运行时变换编辑（`MatrixTransform`）
  - 纹理预览（`DescriptorImage` / `ImageInfo`）
  - 更完整的 Inspector 面板（材质、状态、统计信息等）
