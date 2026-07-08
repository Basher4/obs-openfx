#include "plugin_cache.h"

#include <obs-module.h>
#include <plugin-support.h>

#include <QDir>
#include <QStringList>

namespace {
constexpr std::string_view ENVVAR_OFX_PLUGIN_PATH = "OFX_PLUGIN_PATH";
}

namespace ofx {
bool PluginCache::Initialize(bool force)
{
    QStringList dirs_to_scan;

    if (m_Initialized && !force) {
        return false;
    }

    const auto envvar = qEnvironmentVariable(ENVVAR_OFX_PLUGIN_PATH.data());
    if (!envvar.isEmpty()) {
        dirs_to_scan << envvar.split(':');
    }

    DefaultPlatformDirs(dirs_to_scan);

    for (auto &dir : dirs_to_scan) {
        auto dir_string = dir.toLocal8Bit();
        obs_log(LOG_INFO, "Found plugin %s", dir_string.data());
    }

    m_Initialized = true;
    return true;
}
} // namespace ofx