#ifndef CAMERA_H
#define CAMERA_H

#include "gramarye_renderer/renderer.h"

// Opaque handles for camera and aspect fit
// These are backend-specific types that are cast to/from by implementations
typedef void* CameraHandle;
typedef void* AspectFitHandle;

// Camera transformation functions are part of the renderer interface
// since they depend on window/viewport state managed by the renderer.
// See Renderer_world_to_screen() and Renderer_screen_to_world() in renderer.h

#endif // CAMERA_H

