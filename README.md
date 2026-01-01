# gramarye-renderer-interface

Abstract interface library for renderer, input, camera, and window operations in the Gramarye game engine.

## Overview

gramarye-renderer-interface provides backend-agnostic interfaces that can be implemented by different renderer backends (e.g., raylib, OpenGL, Vulkan). This allows game libraries and systems to work with renderers without depending on specific backend implementations.

## Features

- **Renderer Interface**: Drawing commands, resource management, frame management
- **Input Provider Interface**: Key and mouse input handling
- **Camera Transformations**: World-to-screen and screen-to-world coordinate transformations
- **Window Management**: Query render and screen dimensions

## Dependencies

- No external dependencies (pure interface library)
- No backend-specific code (raylib, OpenGL, etc.)
- No game-specific code

## Usage

### Renderer Interface

```c
#include "gramarye_renderer/renderer.h"

Renderer* renderer = RendererRaylib_create();  // Backend-specific creation
Renderer_init(renderer, 800, 600, "Game", WINDOW_FLAG_VSYNC);

Renderer_begin_frame(renderer);
// ... draw commands ...
Renderer_end_frame(renderer);
```

### Input Provider Interface

```c
#include "gramarye_renderer/input_provider.h"

InputProvider* input = InputProviderRaylib_create();  // Backend-specific creation
if (InputProvider_is_key_pressed(input, INPUT_KEY_W)) {
    // Handle input
}
```

### Camera Transformations

```c
#include "gramarye_renderer/renderer.h"

RenderVector2 worldPos = {100.0f, 200.0f};
RenderVector2 screenPos = Renderer_world_to_screen(renderer, camera, aspectFit, worldPos);
```

## Integration

This library is designed to be used as a submodule in game projects. Renderer implementations (like gramarye-raylib-implementation) implement the interfaces defined here.

