#pragma once
#if defined(_WIN32)
# if defined(ENVIRONMENT_EXPORTS)
#  define ENVIRONMENT_API __declspec(dllexport)
# else
#  define ENVIRONMENT_API __declspec(dllimport)
# endif
#else
# define ENVIRONMENT_API
#endif
extern "C" ENVIRONMENT_API const char* DynamicFunc() noexcept;
