#include <stdbool.h>
#include <assert.h>

#include "../util.h"
#include "../array_list/array_list.h"
#include "./animation.h"

static Array_List *animation_definition_storage;
static Array_List *animation_storage;

void animation_init(void)
{
    animation_definition_storage = array_list_create(sizeof(Animation_Definition),0);
    animation_storage = array_list_create(sizeof(Animation),0);
}

usize animation_definition_create(Sprite_Sheet *sprite_sheet, f32 *durations, u8 *rows, u8 *columns, u8 frame_count)
{
    assert(frame_count <= MAX_FRAMES);

    Animation_Definition def = {0};

    def.sprite_sheet = sprite_sheet;
    def.frame_count = frame_count;

    for (u8 i = 0; i < frame_count; i++)
    {
        def.frames[i] = (Animation_Frame){
            .column = columns[i],
            .row = rows[i],
            .duration = durations[i]
        };
    }
    
    return array_list_append(animation_definition_storage, &def);
}

usize animation_create(usize animation_definition_id, bool does_loop)
{
    usize id = animation_storage->len;

    Animation_Definition *adef = array_list_get(animation_definition_storage,animation_definition_id,__FILE__,__LINE__);

    if (adef == NULL)
    {
        ERROR_EXIT("Animation definition not found!");
    }

    for (usize i = 0; i < animation_storage->len; i++)
    {
        Animation *animation = array_list_get(animation_storage,i,__FILE__,__LINE__);
        if (!animation->is_active){
            id = i;
            break;
        }
    }
    
    if (id == animation_storage->len)
    {
        array_list_append(animation_storage,&((Animation){0}));
    }

    Animation *animation = array_list_get(animation_storage,id,__FILE__,__LINE__);

    *animation = (Animation) {
        .definition = adef,
        .does_loop = does_loop,
        .is_active = true,
    };

    return id;
}

void animation_destory(usize id)
{
    Animation *animation = array_list_get(animation_storage,id,__FILE__,__LINE__);
    animation->is_active = false;
}

Animation* animation_get(usize id)
{
    return array_list_get(animation_storage,id,__FILE__,__LINE__);
}

void animation_update(f32 dt)
{
    for (usize i = 0; i < animation_storage->len; ++i)
    {
        Animation *animation = array_list_get(animation_storage,i,__FILE__,__LINE__);
        Animation_Definition *adef = animation->definition;

        animation->current_frame_time -= dt;

        if (animation->current_frame_time <= 0)
        {
            animation->current_frame_index += 1;

            if (animation->current_frame_index == animation->definition->frame_count)
            {
                if (animation->does_loop) {
                    animation->current_frame_index = 0;
                } else {
                    animation->current_frame_index -= 1;
                }
            }

            animation->current_frame_time = adef->frames[animation->current_frame_index].duration;
        }
    }
}
