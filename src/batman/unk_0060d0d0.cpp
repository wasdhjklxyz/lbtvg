// batman/unk_0060d0d0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x0060d0d0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0060d0d0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

// GLOBAL: LEGOBATMAN 0x00aca8cc
extern i32 g_unk_00aca8cc;
// GLOBAL: LEGOBATMAN 0x00aca8d0
extern i32 g_unk_00aca8d0;
// FUNCTION: LEGOBATMAN 0x0060d0f0
void Unk_SetPair_0060d0f0(i32 a, i32 b) {
  g_unk_00aca8cc = a;
  g_unk_00aca8d0 = b;
}

// STUB: LEGOBATMAN 0x0060d110
// does not compile yet: C2143: syntax error : missing ';' before '*'
#if 0
// from saga-pc legoapi/levels.cpp
LEVELDATA *Levels_ConfigureList(char *path, VARIPTR *buffer, VARIPTR *buffer_end, i32 max_count, i32 *count_out,
                                    void *set_defaults_fn) {
        NUFPAR *parser;
        LEVELDATA *level_data;
        LEVELDATA *current_level;
        i32 in_level_config;
        i32 level_count;

        parser = NuFParCreate(path);
        if (parser == NULL) {
            LevelsConfigDiagnostic(path);
        }
        MAXLDATA = max_count;
        level_data = (LEVELDATA *)((buffer->addr + 3) & ~3u);
        buffer->void_ptr = level_data;
        current_level = level_data;
        level_count = 0;
        in_level_config = 0;

        while (NuFParGetLine(parser) != 0) {
            NuFParGetWord(parser);
            if (parser->word_buffer_ptr[0] == '\0') {
                continue;
            }

            if (in_level_config) {
                if (NuStrICmp(parser->word_buffer_ptr, "level_end") == 0) {
                    in_level_config = 0;
                    if (current_level->dir[0] == '\0' || current_level->name[0] == '\0' || (current_level->flags & LEVEL_TEST) != 0) {
                        continue;
                    }

                    if ((current_level->flags & LEVEL_NEWGAME) != 0) {
                        NEWGAME_LDATA = current_level;
                    }
                    if ((current_level->flags & LEVEL_LOADGAME) != 0) {
                        LOADGAME_LDATA = current_level;
                    }

                    level_count++;
                    current_level++;
                    continue;
                }

                if (NuStrICmp(parser->word_buffer_ptr, "dir") == 0) {
                    if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buffer_ptr) < 0x40) {
                        NuStrCpy(current_level->dir, parser->word_buffer_ptr);
                    }
                } else if (NuStrICmp(parser->word_buffer_ptr, "file") == 0) {
                    if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buffer_ptr) < 0x20) {
                        NuStrCpy(current_level->name, parser->word_buffer_ptr);
                    }
                }

                if (NuStrICmp(parser->word_buffer_ptr, "test_level") == 0) {
                    current_level->flags |= LEVEL_TEST;
                } else if (NuStrICmp(parser->word_buffer_ptr, "intro_level") == 0) {
                    current_level->flags |= LEVEL_INTRO;
                } else if (NuStrICmp(parser->word_buffer_ptr, "midtro_level") == 0 ||
                           NuStrICmp(parser->word_buffer_ptr, "cutscene_level") == 0) {
                    current_level->flags |= LEVEL_MIDTRO;
                } else if (NuStrICmp(parser->word_buffer_ptr, "outro_level") == 0) {
                    current_level->flags |= LEVEL_OUTRO;
                } else if (NuStrICmp(parser->word_buffer_ptr, "status_level") == 0) {
                    current_level->flags &= ~LEVEL_GAMEPLAY;
                    current_level->flags &= ~LEVEL_TERRAIN;
                    current_level->flags |= LEVEL_STATUS;
                } else if (NuStrICmp(parser->word_buffer_ptr, "newgame_level") == 0) {
                    if (NEWGAME_LDATA == NULL) {
                        current_level->flags |= LEVEL_NEWGAME;
                    }
                } else if (NuStrICmp(parser->word_buffer_ptr, "loadgame_level") == 0) {
                    if (LOADGAME_LDATA == NULL) {
                        current_level->flags |= LEVEL_LOADGAME;
                    }
                }
                continue;
            }

            if (NuStrICmp(parser->word_buffer_ptr, "level_start") == 0 && level_count < MAXLDATA) {
                i32 i;

                current_level->dir[0] = '\0';
                current_level->name[0] = '\0';
                current_level->override_index = -1;
                current_level->index = (i16)level_count;
                current_level->flags = 0xe;
                current_level->callbacks[0] = NULL;
                current_level->callbacks[1] = NULL;
                current_level->callbacks[2] = NULL;
                current_level->callbacks[3] = NULL;
                current_level->callbacks[4] = NULL;
                current_level->callbacks[5] = NULL;
                current_level->callbacks[6] = NULL;

                current_level->display.farclip_hack = PCKeyboardDefaultValue;
                current_level->display.near_clip = 0.15f;
                current_level->display.far_clip = 20000;
                current_level->display.bg_red_bottom = 0;
                current_level->display.bg_red_top = 0;
                current_level->display.bg_green_bottom = 0;
                current_level->display.bg_green_top = 0;
                current_level->display.bg_blue_bottom = 0;
                current_level->display.bg_blue_top = 0;

                current_level->music_index = -1;
                current_level->sfx_ambient = -1;
                current_level->max_ter_platforms = 0x80;
                current_level->max_ter_groups = 0x100;
                current_level->music_other_index = -1;
                current_level->secondary_index = -1;
                current_level->mipmap_mode = 3;
                current_level->blob_shadow_alpha = 0x7f;
                current_level->dfs_mode = -1;
                current_level->area_index = -1;
                current_level->cam_tilt = 0.0f;
                current_level->hover_height = 0.0f;

                current_level->water_ripple_start_rgba[0] = 0x50;
                current_level->water_ripple_start_rgba[1] = 0x50;
                current_level->water_ripple_start_rgba[2] = 0x50;
                current_level->water_ripple_start_rgba[3] = 0x32;
                current_level->water_ripple_end_rgba[0] = 0;
                current_level->water_ripple_end_rgba[1] = 0;
                current_level->water_ripple_end_rgba[2] = 0;
                current_level->water_ripple_end_rgba[3] = 0;

                current_level->water_ripple_life = 0.5f;
                current_level->cam_pullback_dist = 0.0f;
                current_level->cam_lateral_dist = 0.0f;
                current_level->reflection_y = LevelConfigFarDistance;
                current_level->area_level_index = -1;
                current_level->blob_shadow_fade_near = 5;
                current_level->blob_shadow_fade_far = 10;
                current_level->cam_pos_seek = 5;
                current_level->cam_angle_seek = 5;
                current_level->reflection_range = 10;
                current_level->raycast_step = 5;
                current_level->platform_scan_distance = 5;
                current_level->conveyor_x_speed = 0.0f;
                current_level->conveyor_z_speed = 0.0f;

                for (i = 0; i < 6; i++) {
                    current_level->music_tracks[i] = -1;
                }

                in_level_config = 1;
                if (set_defaults_fn != NULL) {
                    ((LEVELSETDEFAULTS)set_defaults_fn)(current_level);
                }
            }
        }

        NuFParDestroy(parser);
        if (level_count > 0) {
            buffer->void_ptr = current_level;
            if (count_out != NULL) {
                *count_out = level_count;
            }
            return level_data;
        }
        LevelsConfigDiagnostic(path);
        return NULL;
    }
#endif
