/*
OpenAVX for OBS Studio
Copyright (C) 2026 Saif Mukhtar <saifmukhtar@openavx.xyz>

This program is free software; you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation; either version 2 of the License, or
(at your option) any later version.
*/

#include <obs-module.h>
#include <plugin-support.h>
#include <openavx.h>
#include "openavx-source.h"
#include "openavx-output.h"
#include "openavx-filter.h"
#ifdef ENABLE_FRONTEND_API
#include "openavx-output-controller.h"
#endif
#if defined(ENABLE_FRONTEND_API) && defined(ENABLE_QT)
#include "openavx-output-dialog.hpp"
#endif
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdio.h>
#include <string.h>
static HMODULE g_bundled_opus_dll = NULL;
#endif

OBS_DECLARE_MODULE()
OBS_MODULE_USE_DEFAULT_LOCALE(PLUGIN_NAME, "en-US")

static void openavx_obs_log_cb(oavx_log_level_e level, const char *module, const char *message, void *user_ctx)
{
	(void)user_ctx;
	int obs_level = LOG_INFO;
	switch (level) {
	case OAVX_LOG_ERROR:
		obs_level = LOG_ERROR;
		break;
	case OAVX_LOG_WARN:
		obs_level = LOG_WARNING;
		break;
	case OAVX_LOG_DEBUG:
		obs_level = LOG_DEBUG;
		break;
	case OAVX_LOG_QUIET:
		return;
	case OAVX_LOG_INFO:
	default:
		obs_level = LOG_INFO;
		break;
	}
	obs_log(obs_level, "[core/%s] %s", module ? module : "avx", message ? message : "");
}

bool openavx_obs_has_bundled_opus(void)
{
#ifdef _WIN32
	return g_bundled_opus_dll != NULL;
#else
	return false;
#endif
}

bool obs_module_load(void)
{
#ifdef _WIN32
	HMODULE self_mod = NULL;
	if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
			       (LPCSTR)(uintptr_t)&obs_module_load, &self_mod) &&
	    self_mod) {
		char mod_path[MAX_PATH] = {0};
		DWORD len = GetModuleFileNameA(self_mod, mod_path, MAX_PATH);
		if (len > 0 && len < MAX_PATH) {
			char *sep = strrchr(mod_path, '\\');
			if (!sep)
				sep = strrchr(mod_path, '/');
			if (sep) {
				*(sep + 1) = '\0';
				char opus_path[MAX_PATH] = {0};
				if (snprintf(opus_path, sizeof(opus_path), "%sopus.dll", mod_path) > 0) {
					g_bundled_opus_dll = LoadLibraryA(opus_path);
				}
			}
		}
	}
#endif
	oavx_set_log_callback(openavx_obs_log_cb, NULL);
	obs_log(LOG_INFO, "plugin loaded successfully (version %s)", PLUGIN_VERSION);
	obs_log(LOG_INFO, "linked against core engine: %s", oavx_version());
#ifdef _WIN32
	obs_log(g_bundled_opus_dll ? LOG_INFO : LOG_WARNING, "bundled opus.dll preload: %s",
		g_bundled_opus_dll ? "loaded" : "not found");
#endif

	openavx_source_global_init();

	obs_register_source(&openavx_source_info);
	obs_log(LOG_INFO, "registered 'openavx_source' input source");

	obs_register_source(&openavx_filter_info);
	obs_register_source(&openavx_audio_filter_info);
	obs_log(LOG_INFO, "registered 'openavx_filter' and 'openavx_audio_filter' ISO filters");

	obs_register_output(&openavx_output_info);
	obs_register_output(&openavx_video_output_info);
	obs_log(LOG_INFO, "registered 'openavx_output' and 'openavx_video_output' backends");

#ifdef ENABLE_FRONTEND_API
	openavx_output_controller_init();
#ifdef ENABLE_QT
	openavx_output_ui_init();
	obs_log(LOG_INFO, "registered Tools -> OpenAVX Output Settings menu item");
#endif
#endif

	return true;
}

void obs_module_unload(void)
{
#if defined(ENABLE_FRONTEND_API) && defined(ENABLE_QT)
	openavx_output_ui_shutdown();
#endif
#ifdef ENABLE_FRONTEND_API
	openavx_output_controller_shutdown();
#endif
	openavx_source_global_shutdown();
	oavx_set_log_callback(NULL, NULL);
#ifdef _WIN32
	if (g_bundled_opus_dll) {
		FreeLibrary(g_bundled_opus_dll);
		g_bundled_opus_dll = NULL;
	}
#endif
	obs_log(LOG_INFO, "plugin unloaded");
}
