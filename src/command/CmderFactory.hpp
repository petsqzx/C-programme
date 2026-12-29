#pragma once
#include "Command.hpp"
#include "common/Singleton.hpp"
#include <functional>
#include <unordered_map>
namespace adas {
using Cmder = std::function<void(PoseHandler&)>;
class CmderFactory final {
    friend class Singleton<CmderFactory>;
public:
    CmderFactory(const CmderFactory&) = delete;
    CmderFactory& operator=(const CmderFactory&) = delete;
    const Cmder* Find(char command) const noexcept {
        const auto it = commands.find(command);
        return it == commands.end() ? nullptr : &it->second;
    }
private:
    CmderFactory() = default;
    const std::unordered_map<char, Cmder> commands{
        {'M', MoveCommand{}}, {'L', TurnLeftCommand{}}, {'R', TurnRightCommand{}},
        {'F', FastCommand{}}, {'B', ReverseCommand{}}};
};
}
