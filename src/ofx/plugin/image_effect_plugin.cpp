#include "image_effect_plugin.h"

#include "ofxImageEffect.h"

#include <cstring>
#include <format>

using namespace ofx::plugin;

std::expected<void, std::string> ImageEffectPlugin::Initialize(OfxHost *host)
{
    if (m_OfxPlugin->pluginIdentifier == nullptr) {
        auto err_msg = std::format("Plugin does not have a valid identifier");
        return std::unexpected(err_msg);
    }

    if (strcmp(m_OfxPlugin->pluginApi, kOfxImageEffectPluginApi) != 0) {
        auto err_msg = std::format("{}: API '{}' is not supported", Name(), m_OfxPlugin->pluginApi);
        return std::unexpected(err_msg);
    }

    if (m_OfxPlugin->apiVersion != kOfxImageEffectPluginApiVersion) {
        auto err_msg = std::format("{}: API version '{}' is not supported", Name(), m_OfxPlugin->apiVersion);
        return std::unexpected(err_msg);
    }

    if (m_OfxPlugin->setHost == nullptr) {
        auto err_msg = std::format("{}: Plugin does not have a valid setHost function", Name());
        return std::unexpected(err_msg);
    }

    m_OfxPlugin->setHost(host);
    return {};
}

OfxStatus ImageEffectPlugin::EntryPoint(const char *action, const void *handle, OfxPropertySetHandle inArgs,
                             OfxPropertySetHandle outArgs)
{
    return m_OfxPlugin->mainEntry(action, handle, inArgs, outArgs);
}
