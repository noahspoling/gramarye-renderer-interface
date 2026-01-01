#ifndef RENDERER_H
#define RENDERER_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

typedef struct Renderer Renderer;
typedef struct RenderTexture RenderTexture;
typedef struct RenderFont RenderFont;

typedef struct {
    float x, y, width, height;
} RenderRect;

typedef struct {
    float x, y;
} RenderVector2;

typedef struct {
    uint8_t r, g, b, a;
} RenderColor;

// Window configuration flags (backend-agnostic)
typedef enum {
    WINDOW_FLAG_NONE = 0,
    WINDOW_FLAG_VSYNC = 1 << 0,
    WINDOW_FLAG_RESIZABLE = 1 << 1,
    WINDOW_FLAG_BORDERLESS = 1 << 2,
    WINDOW_FLAG_MSAA_4X = 1 << 3,
    // Add more flags as needed
} WindowFlags;

typedef enum {
    RENDER_COMMAND_TYPE_NONE,
    RENDER_COMMAND_TYPE_TRIANGLE,
    RENDER_COMMAND_TYPE_RECTANGLE,
    RENDER_COMMAND_TYPE_RECTANGLE_LINES,
    RENDER_COMMAND_TYPE_TEXTURE,
    RENDER_COMMAND_TYPE_TEXTURE_PRO,
    RENDER_COMMAND_TYPE_TEXT,
    RENDER_COMMAND_TYPE_CIRCLE,
    RENDER_COMMAND_TYPE_BEGIN_LAYER,
    RENDER_COMMAND_TYPE_END_LAYER,
    RENDER_COMMAND_TYPE_BEGIN_2D,
    RENDER_COMMAND_TYPE_END_2D,
    RENDER_COMMAND_TYPE_BEGIN_3D,
    RENDER_COMMAND_TYPE_END_3D,
    RENDER_COMMAND_TYPE_BEGIN_UI,
    RENDER_COMMAND_TYPE_END_UI,
    RENDER_COMMAND_TYPE_BEGIN_CLIP,
    RENDER_COMMAND_TYPE_END_CLIP,
    RENDER_COMMAND_TYPE_BEGIN_DEBUG,
    RENDER_COMMAND_TYPE_END_DEBUG,
    RENDER_COMMAND_TYPE_CUSTOM,
} RenderCommandType;

typedef struct {
    RenderCommandType type;
    RenderRect bounds;
    RenderColor color;
    union {
        struct {
            void* textureHandle;
            RenderRect srcRect;
            float rotation;
            RenderVector2 origin;
        } texture;
        struct {
            float thickness;
        } lines;
        struct {
            const char* text;
            void* fontHandle;
            float fontSize;
            float spacing;
        } text;
    } data;
} RenderCommand;

// Opaque handles for camera and aspect fit (backend-specific implementations)
typedef void* CameraHandle;
typedef void* AspectFitHandle;

typedef struct RendererVTable {
    //Initialization
    void (*init)(Renderer* renderer, int width, int height, const char* title, WindowFlags flags);
    void (*close)(Renderer* renderer);

    //Frame management
    void (*begin_frame)(Renderer* renderer);
    void (*end_frame)(Renderer* renderer);

    //Drawing
    void (*execute_command)(Renderer* renderer, const RenderCommand* command);
    void (*execute_commands)(Renderer* renderer, const RenderCommand* commands, size_t count);

    // Resources
    void* (*load_texture)(Renderer* renderer, const char* path);
    void (*unload_texture)(Renderer* renderer, void* textureHandle);
    void* (*load_font)(Renderer* renderer, const char* path, float fontSize);
    void (*unload_font)(Renderer* renderer, void* fontHandle);
    
    // Render textures (for off-screen rendering)
    RenderTexture* (*create_render_texture)(Renderer* renderer, int width, int height);
    void (*destroy_render_texture)(Renderer* renderer, RenderTexture* renderTexture);
    void (*begin_render_texture)(Renderer* renderer, RenderTexture* renderTexture);
    void (*end_render_texture)(Renderer* renderer);
    void* (*get_render_texture_texture)(Renderer* renderer, RenderTexture* renderTexture);  // Returns texture handle for drawing

    // Query functions
    bool (*should_close)(Renderer* renderer);
    float (*get_delta_time)(Renderer* renderer);
    RenderVector2 (*get_mouse_position)(Renderer* renderer);
    RenderVector2 (*get_window_size)(Renderer* renderer);
    
    // Window dimension queries
    int (*get_render_width)(Renderer* renderer);
    int (*get_render_height)(Renderer* renderer);
    int (*get_screen_width)(Renderer* renderer);
    int (*get_screen_height)(Renderer* renderer);
    
    // Camera transformations (depend on window/viewport state)
    RenderVector2 (*world_to_screen)(Renderer* renderer, CameraHandle camera, AspectFitHandle aspectFit, RenderVector2 world);
    RenderVector2 (*screen_to_world)(Renderer* renderer, CameraHandle camera, AspectFitHandle aspectFit, RenderVector2 screen);
    
    // Camera property accessors (for zoom, scale, etc.)
    float (*get_camera_zoom)(Renderer* renderer, CameraHandle camera);
    float (*get_aspect_fit_scale)(Renderer* renderer, AspectFitHandle aspectFit);
} RendererVTable;

struct Renderer {
    const RendererVTable* vtable;
    void* backendData;  // Backend-specific data
};

// Renderer functions
void Renderer_init(Renderer* renderer, int width, int height, const char* title, WindowFlags flags);

// Helper function to get default window flags
WindowFlags Renderer_get_default_window_flags(void);
void Renderer_close(Renderer* renderer);
void Renderer_begin_frame(Renderer* renderer);
void Renderer_end_frame(Renderer* renderer);
void Renderer_execute_command(Renderer* renderer, const RenderCommand* command);
void Renderer_execute_commands(Renderer* renderer, const RenderCommand* commands, size_t count);
void* Renderer_load_texture(Renderer* renderer, const char* path);
void Renderer_unload_texture(Renderer* renderer, void* textureHandle);
void* Renderer_load_font(Renderer* renderer, const char* path, float fontSize);
void Renderer_unload_font(Renderer* renderer, void* fontHandle);
bool Renderer_should_close(Renderer* renderer);
float Renderer_get_delta_time(Renderer* renderer);
RenderVector2 Renderer_get_mouse_position(Renderer* renderer);
RenderVector2 Renderer_get_window_size(Renderer* renderer);

// Window dimension query functions
int Renderer_get_render_width(Renderer* renderer);
int Renderer_get_render_height(Renderer* renderer);
int Renderer_get_screen_width(Renderer* renderer);
int Renderer_get_screen_height(Renderer* renderer);

// Camera transformation functions
RenderVector2 Renderer_world_to_screen(Renderer* renderer, CameraHandle camera, AspectFitHandle aspectFit, RenderVector2 world);
RenderVector2 Renderer_screen_to_world(Renderer* renderer, CameraHandle camera, AspectFitHandle aspectFit, RenderVector2 screen);

// Camera property accessors
float Renderer_get_camera_zoom(Renderer* renderer, CameraHandle camera);
float Renderer_get_aspect_fit_scale(Renderer* renderer, AspectFitHandle aspectFit);

// Render texture functions
RenderTexture* Renderer_create_render_texture(Renderer* renderer, int width, int height);
void Renderer_destroy_render_texture(Renderer* renderer, RenderTexture* renderTexture);
void Renderer_begin_render_texture(Renderer* renderer, RenderTexture* renderTexture);
void Renderer_end_render_texture(Renderer* renderer);
void* Renderer_get_render_texture_texture(Renderer* renderer, RenderTexture* renderTexture);

#endif // RENDERER_H

