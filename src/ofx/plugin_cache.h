#pragma once

#include "QStringList"

namespace ofx {

class PluginCache {
public:
    // (Re)scan all registered directories to look for OFX plugins.
    bool Initialize(bool force = false);

private:
    // Add default directories on the platform.
    static void DefaultPlatformDirs(QStringList &paths);

    bool m_Initialized = false;
};

} // namespace ofx