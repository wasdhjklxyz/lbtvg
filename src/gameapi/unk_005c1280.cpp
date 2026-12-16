// gameapi/unk_005c1280.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x005c1280
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_005c1280(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

// STUB: LEGOBATMAN 0x005c12a0
// does not compile yet: C2065: 'WORLDINFO' : undeclared identifier
#if 0
// from saga-pc legoapi/players.cpp
void Players_InitPositions(WORLDINFO *world) {
    i32 bonus = world->area != NULL && (world->area->flags & AREAFLAG_BONUS_AREA) != 0;
    NUGSPLINE *spline;
    i32 first_pair;
    i32 index;
    for (index = 0; index < 8; ++index) {
        PlayerStart[index].position = &v000;
        PlayerStart[index].angle = 0;
    }
    if (world->start_door != NULL && !bonus) {
        spline = world->start_door->spline;
        first_pair = 2;
    } else {
        if (PlayerStartSplineIndex != -1) {
            spline = world->camera_splines[PlayerStartSplineIndex];
        } else {
            spline = NULL;
        }
        first_pair = 0;
    }
    if (spline != NULL) {
        i32 pair = first_pair;
        for (index = 0; index < 8; ++index) {
            NUVEC direction;
            i32 point = pair * 2;
            PlayerStart[index].position = &spline->pts[point];
            NuVecSub(&direction, &spline->pts[point + 1], PlayerStart[index].position);
            PlayerStart[index].angle = NuAtan2D(direction.x, direction.z);
            ++pair;
            if (pair * 2 + 2 > spline->length) {
                pair = first_pair;
            }
        }
        if (bonus && spline->length >= 4) {
            i32 count = spline->length / 4;
            i32 start = qrand() / (65535 / count + 1) * 4;
            PlayerStart[0].position = &spline->pts[start];
            PlayerStart[0].angle =
                NuAtan2D(spline->pts[start + 1].x - PlayerStart[0].position->x, spline->pts[start + 1].z - PlayerStart[0].position->z);
            PlayerStart[1].position = &spline->pts[start + 2];
            PlayerStart[1].angle =
                NuAtan2D(spline->pts[start + 3].x - PlayerStart[0].position->x, spline->pts[start + 3].z - PlayerStart[1].position->z);
        }
    }
    if (HUB_ADATA != NULL && world->area == HUB_ADATA && last_area != world->area_index && RenderHubFromCutscenePlayer == 0) {
        void *door = NULL;
        if (hub_from_superstory != -1) {
            i32 area = Episode_FindAreaFromFlags(&EDataList[hub_from_superstory], AREAFLAG_VEHICLE_AREA | AREAFLAG_BONUS_AREA, 5);
            door = Door_FindByIndex(world, area, -1, NULL);
        } else if (hub_from_mission != -1) {
            door = Door_FindByName(world, "mission_door");
        } else if (hub_from_arcade != -1) {
            door = Door_FindByName(world, "door_to_network");
        } else if (hub_startoutsidebonusdoor_area != -1) {
            door = Door_FindByIndex(world, hub_startoutsidebonusdoor_area, -1, NULL);
        } else if (last_area != -1) {
            i32 area = last_area;
            i32 episode;
            if ((ADataList[area].flags & AREAFLAG_BONUS_AREA) != 0 && (episode = ADataList[area].episode_index) != -1) {
                area = Episode_FindAreaFromFlags(&EDataList[episode], AREAFLAG_VEHICLE_AREA | AREAFLAG_BONUS_AREA, 5);
                if (area == -1) {
                    area = last_area;
                }
            }
            door = Door_FindByIndex(world, area, -1, NULL);
        }
        if (door != NULL) {
            NuStrCpy(DoorExitName, (const char *)door);
        }
    }
    StartDoorPositions();
    DoorCutSpline = NULL;
    if (DoorExitCameraSplineName[0] != '\0') {
        NUGSPLINE *camera = NuSplineFind(world->current_gscn, DoorExitCameraSplineName);
        DoorCutSpline = camera;
        if (camera != NULL) {
            DoorCutCameraPosition0 = camera->pts[0];
            DoorCutCameraPosition1 = camera->pts[1];
        } else {
            Door_UseCutCam = 0;
        }
    }
    DoorExitCameraSplineName[0] = '\0';
    for (index = 0; index < 8; ++index) {
        PLAYER_POSITION_SOCK position;
        ComplexSockPosition(world->sock_sys, PlayerStart[index].position, -1, -1, &position.sock);
        PlayerStart[index].sock = position.start;
    }
    if (HUB_ADATA != NULL && world->area == HUB_ADATA) {
        hub_from_superstory = -1;
        hub_from_mission = -1;
        hub_from_arcade = -1;
        shop_from_cutsceneplayer = RenderHubFromCutscenePlayer;
        RenderHubFromCutscenePlayer = 0;
    }
}
#endif
