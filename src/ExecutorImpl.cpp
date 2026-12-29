#include "Executor.hpp"
#include "command/CmderFactory.hpp"
#include <algorithm>
#include <new>
namespace adas {
class ExecutorImpl final : public Executor {
public:
    explicit ExecutorImpl(const Pose& p, VehicleType type)
        : state(p, type), factory(Singleton<CmderFactory>::Instance()) {}
    void Execute(const std::string& text) noexcept override {
        // No allocation or captured temporary object during execution.
        std::for_each(text.begin(), text.end(), [this](char c) noexcept {
            if (const auto* command = factory.Find(c)) (*command)(state);
        });
    }
    Pose Query() const noexcept override { return state.Query(); }
private:
    PoseHandler state;
    const CmderFactory& factory;
};
Executor* Executor::NewExecutor(const Pose& p, VehicleType type) noexcept {
    try { return new ExecutorImpl(p, type); } catch (const std::bad_alloc&) { return nullptr; }
}
}
