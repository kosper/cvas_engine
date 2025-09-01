#ifndef CAMERA_H
#define CAMERA_H

#include <Core/defines.h>
#include <Math/mat.h>
#include <Renderer/buffer.h>

/*
 * NOTE: Camera "component". This should be used by the user to specify
 * a projection in the game world.
 */

typedef struct camera {
	mat4f view;
	mat4f projection;
	mat4f view_projection;

	//NOTE: Transform of the camera.
	vec4f position;
	vec4f rotation;

	f32 aspect_ratio;
	f32 nearz, farz;
	f32 fov;

	b8 is_orthographic;

	renderer_buffer buffer; //NOTE: Buffer to upload data to shader.
} camera;

/*
 * NOTE: This function is used to create an orthographic camera projection with a given aspect ratio.
 *
 * PARAM(c): Pointer to a camera struct.
 * PARAM(aspect_ratio): The aspect ratio to use for the camera projection.
 *
 * Returns(b8): True if the camera is created successfully, False if the camera is not initialized for some reason.
 */
CVAS_API b8 ortho_camera_init(camera* c, f32 aspect_ratio);


/*
 * NOTE: This function is used to create a perspective camera projection with a given aspect ratio, fov, and near-far parameters.
 *
 * PARAM(c): Pointer to a camera struct.
 * PARAM(fov): The FIELD OF VIEW to use for the camera projection.
 * PARAM(m_near-m-far): Parameters to specify how far and how close the camera can render.
 * PARAM(aspect_ratio): The aspect ratio to use for the camera projection.
 *
 * Returns(b8): True if the camera is created successfully, False if the camera is not initialized for some reason.
 */
CVAS_API b8 perspective_camera_init(camera* c, f32 fov, f32 aspect_ratio, f32 nearz, f32 farz);

/*
 * NOTE: Shuts down the camera and uninitializes parameters.
 *
 * PARAM(c): Pointer to a camera struct to be shutdown.
 */
CVAS_API void camera_shutdown(camera* c);

/*
 * NOTE: Functions to set position-rotation-translate-rotate etc.
 *
 * Self explanatory.
 */
CVAS_API void camera_set_position(camera* c, vec3f position);
CVAS_API void camera_set_rotation(camera* c, vec3f rotation);

CVAS_API vec3f camera_get_position(camera* c);

CVAS_API void camera_translate(camera* c, vec3f position);
CVAS_API void camera_rotate(camera* c, vec3f rotation);

CVAS_API void camera_resize(camera* c, f32 aspect_ratio);
CVAS_API void camera_set_fov(camera* c, f32 fov);
CVAS_API void camera_set_near_far(camera* c, f32 m_near, f32 m_far);

#endif
