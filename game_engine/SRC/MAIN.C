#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>
#include <glad.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>

#include "engine/global.h"
#include "engine/time/time.h"
#include "engine/config/config.h"
#include "engine/input/input.h"
#include "engine/physics/physics.h"
#include "engine/util.h"
#include "engine/entity/entity.h"
#include "engine/render/render.h"
#include "engine/animation/animation.h"
#include "engine/audio/audio.h"

static Mix_Music *MUSIC_STAGE_1;
static Mix_Chunk *SOUND_JUMP;

static const f32 SPEED_ENEMY_LARGE = 200;
static const f32 SPEED_ENEMY_SMALL = 4000;
static const f32 HEALTH_ENEMY_LARGE = 7;
static const f32 HEALTH_ENEMY_SMALL = 3;

typedef enum collision_layer
{
    COLLISION_LAYER_PLAYER = 1,
    COLLISION_LAYER_ENEMY = 1 << 1,
    COLLISION_LAYER_TERRAIN = 1 << 2
} Collision_Layer;

static bool should_quit = false;
vec4 player_color = {0, 1, 1, 1};
bool player_is_grounded = false;

static void input_handle(Body *body_player)
{
    if (global.input.escape)
    {
        should_quit = true;
    }

    f32 velx = 0;
    f32 vely = body_player->velocity[1];

    if (global.input.right)
    {
        velx += 100;
    }

    if (global.input.left)
    {
        velx -= 100;
    }

    if (global.input.up && player_is_grounded)
    {
        player_is_grounded = false;
        vely = 1600;
        audio_sound_play(SOUND_JUMP);
    }

    body_player->velocity[0] = velx;
    body_player->velocity[1] = vely;
}

void player_on_hit(Body *self, Body *other, Hit hit)
{
    if (other->collision_layer == COLLISION_LAYER_ENEMY)
    {
        player_color[0] = 1;
        player_color[2] = 0;
    }
}

void player_on_hit_static(Body *self, Static_Body *other, Hit hit)
{
    if (hit.normal[1] > 0)
    {
        player_is_grounded = true;
    }
}

void enemy_small_on_hit_static(Body *self, Static_Body *other, Hit hit)
{
    if (hit.normal[0] > 0)
    {
        self->velocity[0] = SPEED_ENEMY_SMALL;
    }

    if (hit.normal[0] < 0)
    {
        self->velocity[0] = -SPEED_ENEMY_SMALL;
    }
}

void enemy_large_on_hit_static(Body *self, Static_Body *other, Hit hit)
{
    if (hit.normal[0] > 0)
    {
        self->velocity[0] = SPEED_ENEMY_LARGE;
    }

    if (hit.normal[0] < 0)
    {
        self->velocity[0] = -SPEED_ENEMY_LARGE;
    }
}

void fire_on_hit(Body *self, Body *other, Hit hit)
{
    if (other->collision_layer == COLLISION_LAYER_ENEMY)
    {
        for (usize i = 0; i < entity_count(); i++)
        {
            Entity *entity = entity_get(i);

            if (entity->body_id == hit.other_id)
            {
                Body *body = physics_body_get(entity->body_id, __FILE__, __LINE__);
                body->is_active = false;
                entity->is_active = false;
                break;
            }
        }
    }
}

int main(int ac, char *av[])
{
    // moudle init
    time_init(60);
    config_init();
    SDL_Window *window = render_init();
    physics_init();
    entity_init();
    animation_init();
    audio_init();

    // Loading sounds

    audio_sound_load(&SOUND_JUMP, "assets/jump.wav");
    audio_music_load(&MUSIC_STAGE_1, "assets/breezys_mega_quest_2_stage_1.mp3");
    audio_music_play(MUSIC_STAGE_1);

    // cursor
    SDL_ShowCursor(false);

    // width height
    i32 window_width, window_height;
    SDL_GetWindowSize(window, &window_width, &window_height);
    f32 width = window_width / render_get_scale();
    f32 height = window_height / render_get_scale();
    
    // masks
    u8 enemy_mask = COLLISION_LAYER_PLAYER | COLLISION_LAYER_TERRAIN;
    u8 player_mask = COLLISION_LAYER_ENEMY | COLLISION_LAYER_TERRAIN;
    u8 fire_mask = COLLISION_LAYER_ENEMY | COLLISION_LAYER_PLAYER;

    // player
    usize player_id = entity_create((vec2){100, 200}, (vec2){24, 24}, (vec2){0, 0}, COLLISION_LAYER_PLAYER, player_mask, false, player_on_hit, player_on_hit_static);

    // Sprite_Sheet sprite_sheet_player;
    // render_sprite_sheet_init(&sprite_sheet_player, "assets/player.png", 24, 24);

    // usize adef_player_walk_id = animation_definition_create(&sprite_sheet_player, (f32[]){0.1, 0.1, 0.1, 0.1, 0.1, 0.1, 0.1}, (u8[]){0, 0, 0, 0, 0, 0}, (u8[]){1, 2, 3, 4, 5, 6, 7}, 7);
    // usize adef_player_idle_id = animation_definition_create(&sprite_sheet_player, (f32[]){0}, (u8[]){0}, (u8[]){0, 1}, 1);
    
    // usize anim_player_walk_id = animation_create(adef_player_walk_id, true);
    // usize anim_player_idle_id = animation_create(adef_player_idle_id, true);

    Entity *player = entity_get(player_id);
    // player->animation_id = anim_player_idle_id;
    Body *body_player = physics_body_get(player->body_id, __FILE__, __LINE__);


    // fire

    usize entity_fire = entity_create((vec2){370, 70}, (vec2){25, 25}, (vec2){0}, 0, fire_mask, true, fire_on_hit, NULL);

    Sprite_Sheet sprite_sheet_fire;
    render_sprite_sheet_init(&sprite_sheet_fire, "assets/fire.png", 24, 24);
    usize adef_fire_id = animation_definition_create(&sprite_sheet_fire, (f32[]){0.1, 0.1, 0.1, 0.1, 0.1, 0.1}, (u8[]){0, 0, 0, 0, 0, 0}, (u8[]){1, 2, 3, 4, 5, 6}, 6);
    usize anim_fire_id = animation_create(adef_fire_id, true);
    
    Entity *fire = entity_get(entity_fire);
    // fire->animation_id = anim_fire_id;

    // static bodies

    u32 static_body_a_id = physics_static_body_create((vec2){width * 0.5 - 12.5, height - 12.5}, (vec2){width - 25, 25}, COLLISION_LAYER_TERRAIN);
    u32 static_body_b_id = physics_static_body_create((vec2){width - 12.5, height * 0.5 - 12.5}, (vec2){25, height - 25}, COLLISION_LAYER_TERRAIN);
    u32 static_body_c_id = physics_static_body_create((vec2){width * 0.5 + 12.5, 12.5}, (vec2){width - 25, 25}, COLLISION_LAYER_TERRAIN);
    u32 static_body_d_id = physics_static_body_create((vec2){12.5, height * 0.5 - 12.5}, (vec2){25, height - 25}, COLLISION_LAYER_TERRAIN);
    u32 static_body_e_id = physics_static_body_create((vec2){width * 0.5, height * 0.5}, (vec2){62.5, 62.5}, COLLISION_LAYER_TERRAIN);
    
    // event

    f32 spawn_timer = 0;
    SDL_Event e;

    // game loop
    while (!should_quit)
    {
        time_update();
        while (SDL_PollEvent(&e))
        {
            switch (e.type)
            {
            case SDL_QUIT:
                should_quit = true;
                break;
            }
        }

// Start

        Entity *player = entity_get(player_id);
        Body *body_player = physics_body_get(player->body_id, __FILE__, __LINE__);
        if (body_player->velocity[0] != 0)
        {
            // player->animation_id = anim_player_walk_id;
        }
        else
        {
            // player->animation_id = anim_player_idle_id;
        }


        Static_Body *static_body_a = physics_static_body_get(static_body_a_id);
        Static_Body *static_body_b = physics_static_body_get(static_body_b_id);
        Static_Body *static_body_c = physics_static_body_get(static_body_c_id);
        Static_Body *static_body_d = physics_static_body_get(static_body_d_id);
        Static_Body *static_body_e = physics_static_body_get(static_body_e_id);

        input_update();
        input_handle(body_player);
        physics_update();
        animation_update(global.time.delta);
        render_begin();
        
        
        spawn_timer -= global.time.delta;

        if (spawn_timer <= 0)
        {
            spawn_timer = (f32)((rand() % 200) + 200) / 100.0f;
            spawn_timer *= 0.2f;

            for (u32 i = 0; i < 3; i++)
            {
                bool is_flipped = rand() % 100 >= 50;

                f32 spawn_x = is_flipped ? 540 : 100;
                usize entity_id = entity_create(
                    (vec2){spawn_x, 200},
                    (vec2){20, 20},
                    (vec2){0, 0},
                    COLLISION_LAYER_ENEMY,
                    enemy_mask,
                    false,
                    NULL,
                    enemy_small_on_hit_static);

                Entity *entity = entity_get(entity_id);
                Body *body = physics_body_get(entity->body_id, __FILE__, __LINE__);

                float speed = SPEED_ENEMY_SMALL * ((rand() % 100) * 0.01) + 100;
                body->velocity[0] = is_flipped ? -speed : speed;
            }
        }

        for (usize i = 0; i < entity_count(); i++)
        {
            Entity *entity = entity_get(i);
            if (entity == player || entity == fire) continue;
            Body *body = physics_body_get(entity->body_id, __FILE__, __LINE__);

            if (body->is_active)
            {
                render_aabb((f32 *)body, TURQUOISE);
            }
            else
            {
                render_aabb((f32 *)body, RED);
            }
        }

        render_aabb((f32 *)static_body_a, WHITE);
        render_aabb((f32 *)static_body_b, WHITE);
        render_aabb((f32 *)static_body_c, WHITE);
        render_aabb((f32 *)static_body_d, WHITE);
        render_aabb((f32 *)static_body_e, WHITE);

// Animation 
        
        for (usize i = 0; i < entity_count(); i++)
        {
            
            Entity *entity = entity_get(i);
            if (entity == fire) continue;
            if (!entity->is_active)
            {
                continue;
            }

            if (entity->animation_id == (usize)-1)
            {
                continue;
            }

            Body *body = physics_body_get(entity->body_id, __FILE__, __LINE__);
            Animation *anim = animation_get(entity->animation_id);
            Animation_Definition *adef = anim->definition;
            Animation_Frame *aframe = &adef->frames[anim->current_frame_index];

            if (body->velocity[0] < 0)
            {
                anim->is_flipped = true;
            }
            else if (body->velocity[0] > 0)
            {
                anim->is_flipped = false;
            }

            render_sprite_sheet_frame(adef->sprite_sheet, aframe->row, aframe->column, body->aabb.position, anim->is_flipped);
            
        }


// End
        render_end(window,-1);

        player_color[0] = 0;
        player_color[2] = 1;
        time_update_late();
    }

    return (EXIT_SUCCESS);
}
