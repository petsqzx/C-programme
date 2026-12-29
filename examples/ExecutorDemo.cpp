#include "Executor.hpp"
#include <iostream>
#include <memory>
#include <string>
int main(int argc, char** argv) {
    using adas::VehicleType;
    if (argc != 3) { std::cerr << "Usage: executor_demo normal|bus|sports COMMANDS\n"; return 1; }
    const std::string name=argv[1], commands=argv[2];
    VehicleType type;
    if (name=="normal") type=VehicleType::NORMAL;
    else if (name=="bus") type=VehicleType::BUS;
    else if (name=="sports") type=VehicleType::SPORTS_CAR;
    else { std::cerr << "Unknown vehicle\n"; return 1; }
    if (commands.find_first_not_of("MLRFB") != std::string::npos) {
        std::cerr << "Commands must contain only M L R F B\n"; return 1;
    }
    std::unique_ptr<adas::Executor> e(adas::Executor::NewExecutor({0,0,'N'},type));
    if (!e) { std::cerr << "Allocation failed\n"; return 2; }
    e->Execute(commands);
    const auto pose=e->Query();
    std::cout << '(' << pose.x << ',' << pose.y << ',' << pose.heading << ")\n";
}
