#ifndef __MGFX_MODEL_H
#define __MGFX_MODEL_H

#include <stdint.h>

#include "rdpq_mat.h"
#include "fgeom.h"

typedef struct mgfx_model_s mgfx_model_t;
typedef struct mgfx_instance_s mgfx_instance_t;
typedef struct mgfx_submesh_s mgfx_submesh_t;
typedef struct mgfx_mesh_s mgfx_mesh_t;
typedef struct mgfx_node_s mgfx_node_t;
typedef struct mgfx_skin_s mgfx_skin_t;
typedef struct mgfx_animation_s mgfx_animation_t;
typedef struct mgfx_animator_s mgfx_animator_t;

typedef struct mgfx_instance_config_s {
    bool disable_drawing;
    uint32_t buffer_count;
} mgfx_instance_config_t;

#ifdef __cplusplus
extern "C" {
#endif

mgfx_model_t *mgfx_model_load(const char *fn);
mgfx_model_t *mgfx_model_load_buf(void *buf, int sz);
void mgfx_model_free(mgfx_model_t *model);
mgfx_instance_t *mgfx_model_instantiate(mgfx_model_t *model, mgfx_instance_config_t *config);

void mgfx_instance_free(mgfx_instance_t *instance);
mgfx_model_t *mgfx_instance_get_model(mgfx_instance_t *instance);
mgfx_node_t *mgfx_instance_get_root_node(mgfx_instance_t *instance);
mgfx_node_t *mgfx_instance_find_node(mgfx_instance_t *instance, const char *name);
void mgfx_instance_draw(mgfx_instance_t *instance);
void mgfx_instance_blend(mgfx_instance_t *dst, mgfx_instance_t *a, mgfx_instance_t *b, float t);
inline void mgfx_instance_blend_with(mgfx_instance_t *a, mgfx_instance_t *b, float t);

mgfx_node_t *mgfx_node_get_parent(mgfx_node_t *node);
uint32_t mgfx_node_get_children_count(const mgfx_node_t *node);
mgfx_node_t *mgfx_node_get_child(mgfx_node_t *node, uint32_t index);

const fm_vec3_t *mgfx_node_get_pos(mgfx_node_t *node);
void mgfx_node_set_pos(mgfx_node_t *node, const fm_vec3_t *pos);
const fm_quat_t *mgfx_node_get_rot(mgfx_node_t *node);
void mgfx_node_set_rot(mgfx_node_t *node, const fm_quat_t *rot);
const fm_vec3_t *mgfx_node_get_scale(mgfx_node_t *node);
void mgfx_node_set_scale(mgfx_node_t *node, const fm_vec3_t *scale);

uint32_t mgfx_model_get_meshes_count(const mgfx_model_t *model);
mgfx_mesh_t *mgfx_model_get_mesh(mgfx_model_t *model, uint32_t index);
mgfx_mesh_t *mgfx_model_find_mesh(mgfx_model_t *model, const char *name);

uint32_t mgfx_model_get_animations_count(const mgfx_model_t *model);
mgfx_animation_t *mgfx_model_get_animation(mgfx_model_t *model, uint32_t index);
mgfx_animation_t *mgfx_model_find_animation(mgfx_model_t *model, const char *name);

float mgfx_animation_get_duration(mgfx_animation_t *animation);

mgfx_animator_t *mgfx_animator_create(mgfx_animation_t *animation, mgfx_instance_t *target);
void mgfx_animator_free(mgfx_animator_t *animator);
bool mgfx_animator_is_looping(mgfx_animator_t *animator);
void mgfx_animator_set_looping(mgfx_animator_t *animator, bool looping);
float mgfx_animator_get_time(mgfx_animator_t *animator);
void mgfx_animator_set_time(mgfx_animator_t *animator, float time);
inline void mgfx_animator_seek(mgfx_animator_t *animator, float time);
void mgfx_animator_set_speed(mgfx_animator_t *animator, float speed);
bool mgfx_animator_is_playing(mgfx_animator_t *animator);
void mgfx_animator_set_playing(mgfx_animator_t *animator, bool playing);
inline void mgfx_animator_play(mgfx_animator_t *animator);
inline void mgfx_animator_pause(mgfx_animator_t *animator);
inline void mgfx_animator_unpause(mgfx_animator_t *animator);
void mgfx_animator_update(mgfx_animator_t *animator, float deltatime);


/// @cond
inline void mgfx_instance_blend_with(mgfx_instance_t *a, mgfx_instance_t *b, float t)
{
    mgfx_instance_blend(a, a, b, t);
}

inline void mgfx_animator_seek(mgfx_animator_t *animator, float time)
{
    mgfx_animator_set_time(animator, time);
}

inline void mgfx_animator_play(mgfx_animator_t *animator)
{
    mgfx_animator_set_playing(animator, true);
}

inline void mgfx_animator_pause(mgfx_animator_t *animator)
{
    mgfx_animator_set_playing(animator, false);
}

inline void mgfx_animator_unpause(mgfx_animator_t *animator)
{
    mgfx_animator_set_playing(animator, true);
}
/// @endcond

#ifdef __cplusplus
}
#endif

#endif
