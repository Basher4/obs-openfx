#include "binary.h"

#include "plugin-support.h"
#include <obs-module.h>

#include <format>

#include <ofxCore.h>

using namespace ofx::plugin;

namespace {
using fn_OfxSetHost_t = OfxStatus (*)(const OfxHost *host);
using fn_OfxGetNumPlugins_t = int (*)();
using fn_OfxGetPlugin_t = OfxPlugin *(*)(int index);
}

template<typename T>
std::expected<T, std::string> resolve(void *dll, const char *symbol)
{
    auto func = reinterpret_cast<T>(os_dlsym(dll, symbol));
    if (!func) {
        auto err_msg = std::format("Failed to resolve {}", symbol);
        return std::unexpected(err_msg);
    }
    return func;
}

DllModule::DllModule(const char *dll_path)
{
    m_ObsHandle = os_dlopen(dll_path);
}

DllModule::DllModule(DllModule &&other) noexcept : m_ObsHandle(other.m_ObsHandle) {
    other.m_ObsHandle = nullptr;
}

DllModule &DllModule::operator=(DllModule &&other) noexcept
{
    if (this != &other) {
        if (m_ObsHandle != other.m_ObsHandle) {
            os_dlclose(m_ObsHandle);
        }

        m_ObsHandle = other.m_ObsHandle;
        other.m_ObsHandle = nullptr;
    }
    return *this;
}

DllModule::~DllModule()
{
    if (m_ObsHandle) {
        os_dlclose(m_ObsHandle);
    }
}

std::expected<Binary, std::string> Binary::Load(const char *path, OfxHost *ofx_host)
{
    DllModule dll(path);

    auto set_host_status = dll.Call<fn_OfxSetHost_t>("OfxSetHost", ofx_host);
    if (set_host_status && set_host_status.value() != kOfxStatOK) {
        auto msg = std::format("Failed to set OfxHost for {}", path);
        return std::unexpected(msg);
    }


    const auto num_plugins = dll.Call<fn_OfxGetNumPlugins_t>("OfxGetNumberOfPlugins");
    if (!num_plugins) {
        return std::unexpected(num_plugins.error());
    }


    std::vector<ImageEffectPluginPtr> plugins;
    plugins.reserve(*num_plugins);

    for (int i = 0; i < *num_plugins; i++) {
        auto plugin = dll.Call<fn_OfxGetPlugin_t>("OfxGetPlugin", i);
        if (!plugin) {
            obs_log(LOG_WARNING, "Plugin %d/%d is not valid", i+1, *num_plugins);
            continue;
        }

        if (*plugin == nullptr) {
            obs_log(LOG_INFO, "Plugin %d/%d is NULL", i+1, *num_plugins);
            continue;;
        }

        auto image_effect = std::make_unique<ImageEffectPlugin>(*plugin);
        if (auto res = image_effect->Initialize(ofx_host); !res) {
            return std::unexpected(res.error());
        }

        plugins.push_back(std::move(image_effect));
    }

    return Binary(std::move(dll), std::move(plugins));
}

Binary::Binary(DllModule&& dll, std::vector<ImageEffectPluginPtr>&& plugins)
    : m_Dll(std::move(dll)), m_Plugins(std::move(plugins))
{}
