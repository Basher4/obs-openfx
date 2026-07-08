#include "plugin_cache.h"

#include <QString>
#include <QStringList>


#if defined(__APPLE__)
const QString PLUGIN_DEFAULT_PATH = "/Library/OFX/Plugins";
#elif defined(__linux__)
const QString PLUGIN_DEFAULT_PATH = "/usr/OFX/Plugins";
#endif

namespace ofx {
void PluginCache::DefaultPlatformDirs(QStringList &paths)
{
    paths.append(PLUGIN_DEFAULT_PATH);
}
} // namespace ofx