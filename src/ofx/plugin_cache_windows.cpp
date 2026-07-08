#include "plugin_cache.h"

#include <string>

#include <obs-module.h>
#include <plugin-support.h>

#include <QString>
#include <QStringList>

#include <Windows.h>
#include <ShlObj.h>


// From OFX Documentation:
// This location is deprecated, and it is returned by the code snippet on English language systems.
// However it should still be examined by hosts for backwards compatibility.
const QString LEGACY_DEFAULT_PATH = R"(C:\Program Files\Common Files\OFX\Plugins)";

static char *WindowsErrorMessage(HRESULT hr);
static QString WindowsStdOfxPluginPath();

namespace ofx {
void PluginCache::DefaultPlatformDirs(QStringList &paths)
{
    auto localised = WindowsStdOfxPluginPath();
    paths.append(localised);

    if (localised != LEGACY_DEFAULT_PATH) {
        paths.append(LEGACY_DEFAULT_PATH);
    }
}
} // namespace ofx

QString WindowsStdOfxPluginPath()
{
    PWSTR path = nullptr;

    // Get the localized name for "Program Files\Common Files"
    HRESULT result = SHGetKnownFolderPath(FOLDERID_ProgramFilesCommon, KF_FLAG_DEFAULT, nullptr, &path);

    if (FAILED(result)) {
        obs_log(LOG_WARNING, "Failed to get the standard OFX plugin path: %s", WindowsErrorMessage(result));
        CoTaskMemFree(path);
        return {};
    }

    auto ret = QString::fromWCharArray(path);
    CoTaskMemFree(path);

    ret.append(R"(\OFX\Plugins)");
    return ret;
}

char *WindowsErrorMessage(HRESULT hr)
{
    static thread_local std::string result;
    LPWSTR message = nullptr;

    const DWORD length = FormatMessageW(
        FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, nullptr, hr,
        MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), reinterpret_cast<LPWSTR>(&message), 0, nullptr);

    if (length == 0) {
        char fallback[32];
        std::snprintf(fallback, sizeof(fallback), "HRESULT 0x%08lX", static_cast<unsigned long>(hr));
        result = fallback;
        return result.data();
    }

    int size = WideCharToMultiByte(CP_UTF8, 0, message, static_cast<int>(length), nullptr, 0, nullptr, nullptr);

    if (size <= 0) {
        char fallback[32];
        std::snprintf(fallback, sizeof(fallback), "HRESULT 0x%08lX", static_cast<unsigned long>(hr));
        result = fallback;
        LocalFree(message);
        return result.data();
    }

    result.resize(static_cast<size_t>(size));
    WideCharToMultiByte(CP_UTF8, 0, message, static_cast<int>(length), result.data(), size, nullptr, nullptr);
    LocalFree(message);

    while (!result.empty() &&
           (result.back() == '\r' || result.back() == '\n' || result.back() == ' ' || result.back() == '\t'))
        result.pop_back();

    return result.data();
}
