# 需求与验收追踪

| 来源 | 要求 | 实现与验收 |
|---|---|---|
| 环境资料包 | C++17、CMake、Git、GoogleTest，静态/动态库练习 | CMakeLists.txt、examples/environment、EnvironmentTest.cpp |
| 高质量编程基础第7、64页 | 默认/指定位置，四方向 M/L/R，测试先行，小步提交 | Executor.hpp、BaseTest.cpp、lab02-red/pass.log |
| 面向对象编程第8、62页 | F 切换、加速移动与转向、封装、继承、多态、解耦 | lab03 标签的 ICommand/PoseHandler，FastTest.cpp |
| 函数式编程第36、65页 | B 切换、B+F、operator()、表驱动、模板单例 | ReverseTest.cpp、FactoryTest.cpp、CmderFactory/Singleton |
| 函数式编程第66页 | 公交车/跑车全状态控制 | VehiclePolicy.cpp，144个矩阵用例及6个序列测试 |
| 提交通知 | 五份报告合并为一个PDF，每份提供对应Git日志和gtest图 | 合并报告、evidence目录 |

## CMake 练习覆盖

1–2：顶层 CMake 与源码/构建目录分离；3：examples/environment 子目录及 bin 输出；
4–5：多源文件、include 目录与 CONFIGURE_DEPENDS 文件收集；6–7：environment_static 静态库的构建与链接；
8：GoogleTest 自动化测试和 CTest 注册；9–10：environment_shared 动态库的导出、链接和运行。
这些步骤在最终工程中累计保留，未为了重复练习删除已完成文件。

## 测试规模

最终220项：环境4、基础18、加速17、倒车29、工厂2、多车型矩阵144、车型序列6。
144项为3车型 × 4状态 × 4朝向 × 3指令；初始坐标设为(5,-7)，验证平移不改变行为。
测试期望来自课件的显式北向结果表，旋转生成其他朝向；不调用被测策略计算期望结果。
红灯阶段失败数依次为14、15、27、85；部分新增用例在既有实现上已通过，符合增量开发。

## 课程约束与局限

不考虑非法初始参数及int32溢出（课件明确约束）；未宣称覆盖率达到100%。
实际验证平台只有Windows/MSVC；跨平台构建脚本尚未在Linux/macOS实测。
报告封面沿用用户提供模板，教师评价、签字等不代填。
学校系统上传和邮件发送属于单独提交动作，不由文档内的通知自动授权执行。
