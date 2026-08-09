#pragma once

#include <expected>
#include <memory>
#include <string>

#include "ofxCore.h"


namespace ofx::plugin {
class ImageEffectPlugin {
public:
    explicit ImageEffectPlugin(OfxPlugin *plugin) : m_OfxPlugin(plugin) {}

    // Initialize the ImageEffect plugin.
    std::expected<void, std::string> Initialize(OfxHost *host);

    OfxStatus EntryPoint(const char *action, const void *handle,
        OfxPropertySetHandle inArgs, OfxPropertySetHandle outArgs);


    [[nodiscard]] const char* Name() const { return m_OfxPlugin->pluginIdentifier; }
    [[nodiscard]] unsigned int MajorVersion() const { return m_OfxPlugin->pluginVersionMajor; }
    [[nodiscard]] unsigned int MinorVersion() const { return m_OfxPlugin->pluginVersionMinor; }

private:
    OfxPlugin const* m_OfxPlugin;
};

using ImageEffectPluginPtr = std::unique_ptr<ImageEffectPlugin>;
}  // namespace ofx::plugin
