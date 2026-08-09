#include "ofx_async_source.h"

#include <obs-module.h>
#include "plugin-support.h"
#include "ofx/plugin/binary.h"
#include "ofx/plugin/image_effect_plugin.h"

namespace {
struct ofx_async_source {
	obs_source_t *source;
};

const char *ofx_get_name(void *);
void *ofx_create(obs_data_t *, obs_source_t *source);
void ofx_destroy(void *data);
obs_source_frame *ofx_filter_video(void *, obs_source_frame *frame);
obs_properties_t *get_properties(void *);
} // namespace


obs_source_info obs_ofx_async_source{
	.id = "basher4.obs-openfx",
	.type = OBS_SOURCE_TYPE_FILTER,
	.output_flags = OBS_SOURCE_ASYNC_VIDEO,
	.get_name = ofx_get_name,
	.create = ofx_create,
	.destroy = ofx_destroy,
    .get_properties = get_properties,
    .update = [](void *, obs_data_t *settings) {
        obs_log(LOG_INFO, "ofx_async_source::update");

        auto dll_path = obs_data_get_string(settings, "plugin_path");
        obs_log(LOG_INFO, "dll path: %s", dll_path);

        auto binary = ofx::plugin::Binary::Load(dll_path, nullptr);
        if (!binary) {
            obs_log(LOG_WARNING, "Failed to load OFX binary with error: %s", binary.error().c_str());
            return;
        }

        for (const auto plugin : binary->Plugins()) {
            obs_log(LOG_INFO, "Found plugin %s", plugin.Name());
        }

    },
	.filter_video = ofx_filter_video,
    .load = []([[maybe_unused]] void *data, obs_data_t *settings) {
        obs_log(LOG_INFO, "ofx_async_source::load");

        auto dll_path = obs_data_get_string(settings, "plugin_path");
        obs_log(LOG_INFO, "dll path: %s", dll_path);

        auto binary = ofx::plugin::Binary::Load(dll_path, nullptr);
        if (!binary) {
            obs_log(LOG_WARNING, "Failed to load OFX binary with error: %s", binary.error().c_str());
            return;
        }

        for (const auto plugin : binary->Plugins()) {
            obs_log(LOG_INFO, "Found plugin %s", plugin.Name());
        }
    },
};


namespace {
const char *ofx_get_name(void *)
{
    return "OpenFX Host in OBS";
}

void *ofx_create(obs_data_t *, obs_source_t *source)
{
    return new ofx_async_source{source};
}

void ofx_destroy(void *data)
{
    delete static_cast<ofx_async_source *>(data);
}

obs_source_frame *ofx_filter_video(void *, obs_source_frame *frame)
{
    return frame;
}

obs_properties_t *get_properties(void *)
{
    auto props = obs_properties_create();

    obs_properties_add_path(props, "plugin_path", "Plugin DLL path", OBS_PATH_FILE, "*.dll *.so", nullptr);

    return props;
}
} // namespace
