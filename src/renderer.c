#include "gramarye_renderer/renderer.h"
#include <stdlib.h>

void Renderer_init(Renderer* renderer, int width, int height, const char* title, WindowFlags flags) {
    if (renderer && renderer->vtable && renderer->vtable->init) {
        renderer->vtable->init(renderer, width, height, title, flags);
    }
}

WindowFlags Renderer_get_default_window_flags(void) {
    return WINDOW_FLAG_VSYNC | WINDOW_FLAG_RESIZABLE | WINDOW_FLAG_MSAA_4X;
}

void Renderer_close(Renderer* renderer) {
    if (renderer && renderer->vtable && renderer->vtable->close) {
        renderer->vtable->close(renderer);
    }
}

void Renderer_begin_frame(Renderer* renderer) {
    if (renderer && renderer->vtable && renderer->vtable->begin_frame) {
        renderer->vtable->begin_frame(renderer);
    }
}

void Renderer_end_frame(Renderer* renderer) {
    if (renderer && renderer->vtable && renderer->vtable->end_frame) {
        renderer->vtable->end_frame(renderer);
    }
}

void Renderer_execute_command(Renderer* renderer, const RenderCommand* command) {
    if (renderer && renderer->vtable && renderer->vtable->execute_command && command) {
        renderer->vtable->execute_command(renderer, command);
    }
}

void Renderer_execute_commands(Renderer* renderer, const RenderCommand* commands, size_t count) {
    if (renderer && renderer->vtable && renderer->vtable->execute_commands && commands) {
        renderer->vtable->execute_commands(renderer, commands, count);
    }
}

void* Renderer_load_texture(Renderer* renderer, const char* path) {
    if (renderer && renderer->vtable && renderer->vtable->load_texture) {
        return renderer->vtable->load_texture(renderer, path);
    }
    return NULL;
}

void Renderer_unload_texture(Renderer* renderer, void* textureHandle) {
    if (renderer && renderer->vtable && renderer->vtable->unload_texture) {
        renderer->vtable->unload_texture(renderer, textureHandle);
    }
}

void* Renderer_load_font(Renderer* renderer, const char* path, float fontSize) {
    if (renderer && renderer->vtable && renderer->vtable->load_font) {
        return renderer->vtable->load_font(renderer, path, fontSize);
    }
    return NULL;
}

void Renderer_unload_font(Renderer* renderer, void* fontHandle) {
    if (renderer && renderer->vtable && renderer->vtable->unload_font) {
        renderer->vtable->unload_font(renderer, fontHandle);
    }
}

bool Renderer_should_close(Renderer* renderer) {
    if (renderer && renderer->vtable && renderer->vtable->should_close) {
        return renderer->vtable->should_close(renderer);
    }
    return false;
}

float Renderer_get_delta_time(Renderer* renderer) {
    if (renderer && renderer->vtable && renderer->vtable->get_delta_time) {
        return renderer->vtable->get_delta_time(renderer);
    }
    return 0.0f;
}

RenderVector2 Renderer_get_mouse_position(Renderer* renderer) {
    if (renderer && renderer->vtable && renderer->vtable->get_mouse_position) {
        return renderer->vtable->get_mouse_position(renderer);
    }
    return (RenderVector2){0.0f, 0.0f};
}

RenderVector2 Renderer_get_window_size(Renderer* renderer) {
    if (renderer && renderer->vtable && renderer->vtable->get_window_size) {
        return renderer->vtable->get_window_size(renderer);
    }
    return (RenderVector2){0.0f, 0.0f};
}

int Renderer_get_render_width(Renderer* renderer) {
    if (renderer && renderer->vtable && renderer->vtable->get_render_width) {
        return renderer->vtable->get_render_width(renderer);
    }
    return 0;
}

int Renderer_get_render_height(Renderer* renderer) {
    if (renderer && renderer->vtable && renderer->vtable->get_render_height) {
        return renderer->vtable->get_render_height(renderer);
    }
    return 0;
}

int Renderer_get_screen_width(Renderer* renderer) {
    if (renderer && renderer->vtable && renderer->vtable->get_screen_width) {
        return renderer->vtable->get_screen_width(renderer);
    }
    return 0;
}

int Renderer_get_screen_height(Renderer* renderer) {
    if (renderer && renderer->vtable && renderer->vtable->get_screen_height) {
        return renderer->vtable->get_screen_height(renderer);
    }
    return 0;
}

RenderVector2 Renderer_world_to_screen(Renderer* renderer, CameraHandle camera, AspectFitHandle aspectFit, RenderVector2 world) {
    if (renderer && renderer->vtable && renderer->vtable->world_to_screen) {
        return renderer->vtable->world_to_screen(renderer, camera, aspectFit, world);
    }
    return (RenderVector2){0.0f, 0.0f};
}

RenderVector2 Renderer_screen_to_world(Renderer* renderer, CameraHandle camera, AspectFitHandle aspectFit, RenderVector2 screen) {
    if (renderer && renderer->vtable && renderer->vtable->screen_to_world) {
        return renderer->vtable->screen_to_world(renderer, camera, aspectFit, screen);
    }
    return (RenderVector2){0.0f, 0.0f};
}

float Renderer_get_camera_zoom(Renderer* renderer, CameraHandle camera) {
    if (renderer && renderer->vtable && renderer->vtable->get_camera_zoom) {
        return renderer->vtable->get_camera_zoom(renderer, camera);
    }
    return 1.0f;
}

float Renderer_get_aspect_fit_scale(Renderer* renderer, AspectFitHandle aspectFit) {
    if (renderer && renderer->vtable && renderer->vtable->get_aspect_fit_scale) {
        return renderer->vtable->get_aspect_fit_scale(renderer, aspectFit);
    }
    return 1.0f;
}

RenderTexture* Renderer_create_render_texture(Renderer* renderer, int width, int height) {
    if (renderer && renderer->vtable && renderer->vtable->create_render_texture) {
        return renderer->vtable->create_render_texture(renderer, width, height);
    }
    return NULL;
}

void Renderer_destroy_render_texture(Renderer* renderer, RenderTexture* renderTexture) {
    if (renderer && renderer->vtable && renderer->vtable->destroy_render_texture) {
        renderer->vtable->destroy_render_texture(renderer, renderTexture);
    }
}

void Renderer_begin_render_texture(Renderer* renderer, RenderTexture* renderTexture) {
    if (renderer && renderer->vtable && renderer->vtable->begin_render_texture) {
        renderer->vtable->begin_render_texture(renderer, renderTexture);
    }
}

void Renderer_end_render_texture(Renderer* renderer) {
    if (renderer && renderer->vtable && renderer->vtable->end_render_texture) {
        renderer->vtable->end_render_texture(renderer);
    }
}

void* Renderer_get_render_texture_texture(Renderer* renderer, RenderTexture* renderTexture) {
    if (renderer && renderer->vtable && renderer->vtable->get_render_texture_texture) {
        return renderer->vtable->get_render_texture_texture(renderer, renderTexture);
    }
    return NULL;
}

