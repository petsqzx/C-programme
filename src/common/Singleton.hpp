#pragma once
namespace adas {
template<class T> class Singleton final {
public:
    static T& Instance() { static T instance; return instance; }
    Singleton(const Singleton&) = delete;
    Singleton& operator=(const Singleton&) = delete;
private:
    Singleton() = delete;
};
}
