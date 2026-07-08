#include "ofx_async_source.h"

#include "ofx/plugin_cache.h"

namespace {
ofx::PluginCache s_PluginCache;

struct ofx_async_source {
	obs_source_t *source;
};

const char *ofx_get_name(void *);
void *ofx_create(obs_data_t *, obs_source_t *source);
void ofx_destroy(void *data);
obs_source_frame *ofx_filter_video(void *, obs_source_frame *frame);
} // namespace


obs_source_info obs_ofx_async_source{
	.id = "basher4.obs-openfx",
	.type = OBS_SOURCE_TYPE_FILTER,
	.output_flags = OBS_SOURCE_ASYNC_VIDEO,
	.get_name = ofx_get_name,
	.create = ofx_create,
	.destroy = ofx_destroy,
	.filter_video = ofx_filter_video,
};


namespace {
const char *ofx_get_name(void *)
{
    return "OpenFX Host in OBS";
}

void *ofx_create(obs_data_t *, obs_source_t *source)
{
    s_PluginCache.Initialize();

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
} // namespace
