#pragma once

#include "image_effect_plugin.h"

#include <expected>
#include <filesystem>
#include <memory>
#include <ranges>
#include <string>
#include <vector>

#include <util/platform.h>

#include "ofxCore.h"

namespace ofx::plugin {
class DllModule {
public:
    explicit DllModule(const char *dll_path);
    DllModule(const DllModule&) = delete;
    DllModule& operator=(const DllModule&) = delete;
    DllModule(DllModule&&) noexcept;
    DllModule& operator=(DllModule&&) noexcept;
    ~DllModule();

    template<typename TFunc, typename... Args>
    std::expected<std::invoke_result_t<TFunc, Args...>, std::string> Call(const char *symbol, Args &&...args)
    {
        if (!m_ObsHandle) {
            return std::unexpected(std::format("DLL failed to load"));
        }

        auto func = reinterpret_cast<TFunc>(os_dlsym(m_ObsHandle, symbol));
        if (!func) {
            auto err_msg = std::format("Failed to resolve {}", symbol);
            return std::unexpected(err_msg);
        }

        auto ret = func(std::forward<Args>(args)...);
        return ret;
    }

private:
    void *m_ObsHandle;
};

class Binary {
public:
    static std::expected<Binary, std::string> Load(const char *path, OfxHost *ofx_host);

    [[nodiscard]] auto Plugins()
    {
        return m_Plugins
            | std::views::transform(
                [](auto& plugin) -> ImageEffectPlugin& {
                    return *plugin;
                }
            );
    }

    [[nodiscard]] auto Plugins() const
    {
        return m_Plugins
            | std::views::transform(
                [](auto& plugin) -> ImageEffectPlugin const& {
                    return *plugin;
                }
            );
    }

public:
    Binary(Binary&) = delete;
    Binary(Binary&&) = default;
    ~Binary() = default;

private:
    Binary(DllModule&& dll, std::vector<ImageEffectPluginPtr>&& plugins);

private:
    DllModule m_Dll;
    std::vector<ImageEffectPluginPtr> m_Plugins;
};
} // namespace ofx::plugin
