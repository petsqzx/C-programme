# C++ 语言程序设计：四次实验与课程大作业

基于教师提供的 `cpp-training-start.zip`。GoogleTest 使用资料包中的原始源码，
保留 `third_party/googletest/LICENSE`；构建无需联网下载依赖。

## 五份作业与版本

| 作业 | 对应资料 | Git 标签 | 累计 GoogleTest 用例 |
|---|---|---|---:|
| 实验一：环境搭建 | 实验1学生资料包及 CMake 练习 | lab01 | 4 |
| 实验二：高质量编程基础 | 高质量编程基础.pptx | lab02 | 22 |
| 实验三：面向对象编程 | 面向对象编程.pptx | lab03 | 39 |
| 实验四：函数式与泛型编程 | 函数式编程和范型编程.pptx 第1–65页 | lab04 | 70 |
| 课程大作业：多车型扩展 | 同一课件第66页 | lab05 | 220 |

课件内编号沿用原课程编号，报告按环境搭建为实验一的顺序编号。
`lab03` 保留 `ICommand` 继承与虚函数多态版本；`lab04` 起改为 `operator()` 函数对象。
`lab05` 是多车型验收点，之后的提交补充运行入口、报告和交付说明。

## 构建与运行

实测环境：Windows x64，MSVC 19.41.34123，CMake 3.29.5，NMake，C++17，Release。
本机旧 MinGW 4.9.2 不支持课程要求的完整 C++17，未作为验证编译器。

Windows 推荐执行 `script\build_and_run.bat`，脚本自动查找 Visual Studio 2022 工具链。
也可在 x64 Native Tools Command Prompt 中运行：

```bat
cmake -S . -B build-course -G "NMake Makefiles" -DCMAKE_BUILD_TYPE=Release -DCMAKE_TRY_COMPILE_CONFIGURATION=Release
cmake --build build-course
ctest --test-dir build-course --output-on-failure
build-course\bin\training_tests.exe --gtest_color=no
build-course\bin\executor_demo.exe bus FLM
build-course\bin\executor_demo.exe sports BFLM
```

两个演示应分别输出 `(-2,2,W)` 与 `(-5,-1,E)`。
Release 和试编译配置保持一致，避免部分 Windows 工具链在中文路径写入调试 PDB 失败。
不同生成器必须使用不同构建目录，不要复用已经配置为 Visual Studio 或 Ninja 的目录。
Linux/macOS 可执行 `bash script/build_and_run.sh`；该路径已提供，但本次未在这些系统实测。

## 接口与规则

```cpp
std::unique_ptr<adas::Executor> executor(
    adas::Executor::NewExecutor({0, 0, 'N'}, adas::VehicleType::SPORTS_CAR));
if (executor) {
    executor->Execute("BFMLR");
    const adas::Pose pose = executor->Query();
}
```

默认车型为普通车，默认位置 `(0,0,N)`。`F`、`B` 分别切换加速与倒车，
两种状态独立、可叠加且跨 Execute 调用保持。倒车时 M 沿朝向反向移动，L/R 转向互换。
所有多格移动均通过单格 Step 顺序执行。Bus 转向前移动，跑车转向后移动；
加速时 Bus 转向前共移动两格，跑车转向前后各移动一格。
课件约束：有效朝向/参数、所有中间坐标在 int32 范围内；不扩展整数溢出语义。
未知字符在内部指令分发中忽略，演示入口则拒绝非法字符。
工厂可能分配内存；NewExecutor 捕获 bad_alloc 并返回 nullptr，调用方必须检查。
Execute 不分配内存；单例初始化由 C++11 规则保证线程安全，但同一 Executor 实例不支持并发修改。

## 工程结构

- `include/Executor.hpp`：对外接口与车型枚举。
- `src/domain/`：位置、朝向与 F/B 状态。
- `src/command/`：无状态函数对象、只读命令表。
- `src/common/`：泛型单例。
- `src/vehicle/`：普通车、公交车、跑车运动策略。
- `examples/environment/`：多源文件、静态库、动态库、测试接入。
- `tests/`：初始化、四方向命令、状态取消/叠加、跨调用、车型矩阵和边界测试。
- `evidence/`：各阶段原始测试日志、Git 日志和结果截图。
- `docs/`：需求追踪、实验说明。

## 查看阶段代码

```sh
git log --oneline --decorate
git show lab03:src/command/ICommand.hpp
git diff lab04 lab05 -- src include tests
```

各阶段 red 日志记录功能实现前的预期失败；pass 日志为相应标签的完整成功运行。
日志是本次实际运行产生，未修改提交时间、未补造历史运行。
最终四个 CTest 项目包含 220 个 GoogleTest 用例和三个可执行程序验证。
