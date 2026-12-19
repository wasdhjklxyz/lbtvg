// gameapi/cutscene/unk_006d06f0.cpp: TU of unknown name after gcutscn.cpp
// (cutscene event dispatch by name; "Fn" names go to a global table).

#include "../../nu2api/nucore/common.h"
#include "cutscene_types.h"
#include <stddef.h>
#include <stdio.h>

int NuStrICmp(const char *a, const char *b);
int NuStrNICmp(const char *a, const char *b, int n);

// Empty debug prints. The linker folds every empty function into 0x006c8d40
// (identical COMDAT folding), so one address hides several functions: an
// external one-argument hook (call kept) and this TU's own varargs print
// (known empty here, so the caller keeps edx live across the call).
void Unk006c8d40(char *name);
void CutsceneDebugPrintf(char *fmt, ...) {}
void Unk006d0330(void *data, i32 a, i32 b);

struct CutsceneFnEntry_s {
  char *name;          // 0x0
  void (*fn)(i32 arg); // 0x4
};

struct CutsceneNamedNode_s {
  CutsceneNamedNode_s *next; // 0x0
  char *name;                // 0x4
  void *data;                // 0x8
};

// GLOBAL: LEGOBATMAN 0x00ad75dc
extern CutsceneFnEntry_s *g_unk00ad75dc;

// FUNCTION: LEGOBATMAN 0x006d06f0
i32 Unk006d06f0(CutsceneNamedNode_s *list, char *name, i32 a, i32 b) {
  CutsceneFnEntry_s *entry = g_unk00ad75dc;
  if (NuStrNICmp(name, "Fn", 2) == 0) {
    for (; entry != NULL && entry->name != NULL; entry++) {
      if (NuStrICmp(name + 2, entry->name) == 0) {
        Unk006c8d40(name);
        if (entry->fn != NULL)
          entry->fn(0);
        return 0;
      }
    }
    return 0;
  }
  for (CutsceneNamedNode_s *node = list; node != NULL; node = node->next) {
    if (NuStrICmp(node->name, name) == 0) {
      Unk006c8d40(name);
      Unk006d0330(node->data, a, b);
      return 0;
    }
  }
  Unk006c8d40(name);
  return 0;
}

// 0x34-byte timed events.
struct CutsceneEvent_s {
  char *name; // 0x00
  i32 type;   // 0x04, 0 = always, 1 = timed
  u8 pad8[0xc - 8];
  u8 flags; // 0x0c, 4 = resettable, 8 = not on the first update
  u8 pad0d[0x2e - 0xd];
  i16 item; // 0x2e, index into the owner's item table, -1 = none
  u8 pad30[0x34 - 0x30];
};

struct CutsceneEvents_s {
  u8 pad0[8];
  i32 count;               // 0x08
  CutsceneEvent_s *events; // 0x0c
};

// 0x50-byte items.
struct CutsceneItem_s {
  u8 pad0[0x44];
  u8 flags; // 0x44, bit 0 = active
  u8 pad45[0x48 - 0x45];
  void *data; // 0x48
  u8 pad4c[0x50 - 0x4c];
};

struct CutsceneItems_s {
  u8 pad0[0x20];
  CutsceneItem_s *items; // 0x20
};

struct CutsceneEventOwner_s {
  CutsceneEventOwner_s *next; // 0x00
  u8 pad4[8 - 4];
  CutsceneEvents_s *events;  // 0x08
  u8 (*states)[4];           // 0x0c, [2] 0xff = live, [3] bit 0 = fired
  i32 i10;                   // 0x10, CutsceneItems_s *
  CutsceneNamedNode_s *list; // 0x14
  u8 pad18[0x38 - 0x18];
  u8 flags; // 0x38, bit 0 = paused
};

// FUNCTION: LEGOBATMAN 0x006d07b0
void Unk006d07b0(CutsceneEventOwner_s *owner, char **name, u8 *flags, i32 on) {
  char buf[32];
  if (on) {
    CutsceneDebugPrintf(*name, *name);
    flags[3] |= 1;
    Unk006d06f0(owner->list, *name, owner->i10, (i32)owner);
  } else {
    sprintf(buf, "reset_%s", *name);
    CutsceneDebugPrintf(*name, buf);
    flags[3] &= ~1;
    Unk006d06f0(owner->list, buf, owner->i10, (i32)owner);
  }
}

i32 Unk006ce030(CutsceneEvent_s *event, void *item, i32 a, f32 t);
i32 Unk006ce380(CutsceneEvent_s *event, i32 a, f32 t);

// GLOBAL: LEGOBATMAN 0x00ad74d4
extern CutsceneEventOwner_s *g_unk00ad74d4;

// STUB: LEGOBATMAN 0x006d0850
// Close: the original copies the first argument into an extra stack slot
// (frame 0x34, reloaded into edx every event); ours reads the argument slot.
void Unk006d0850(i32 a, f32 t, i32 first) {
  for (CutsceneEventOwner_s *owner = g_unk00ad74d4; owner != NULL;
       owner = owner->next) {
    if (owner->flags & 1)
      continue;
    CutsceneEvents_s *events = owner->events;
    CutsceneItems_s *items = (CutsceneItems_s *)owner->i10;
    for (i32 i = 0; i < events->count; i++) {
      CutsceneEvent_s *event = &events->events[i];
      u8 *state = owner->states[i];
      i32 fire = 0;
      if (state[2] == 0xff && (!(state[3] & 1) || (event->flags & 4))) {
        switch (event->type) {
        case 0:
          fire = 1;
          break;
        case 1:
          if ((event->flags & 8) && first == 0 && !(state[3] & 1))
            break;
          if (event->item >= 0) {
            CutsceneItem_s *item = &items->items[event->item];
            if (!(item->flags & 1))
              break;
            if (item->data != NULL)
              fire = Unk006ce030(event, item->data, a, t);
            else
              fire = Unk006ce030(event, item, a, t);
          } else {
            fire = Unk006ce380(event, a, t);
          }
          break;
        }
      }
      if (fire) {
        if (!(state[3] & 1))
          Unk006d07b0(owner, &event->name, state, 1);
      } else if ((state[3] & 1) && (event->flags & 4)) {
        Unk006d07b0(owner, &event->name, state, 0);
      }
    }
  }
}

struct CutLocSys_s {
  char *locators; // 0x0
  char pad4[4];
  u8 count; // 0x8
};
struct CutLocScene_s {
  char pad0[0x1c];
  CutLocSys_s *locator_system;
};
struct CutLocStates_s {
  char *locators;
};
struct INSTNUGCUTSCENE {
  INSTNUGCUTSCENE *next;
  char pad4[0x14];
  char matrix[0x40]; // 0x18
  char pad58[0x58 - 0x58];
};
struct INSTNUGCUTSCENE_V {
  char pad0[0x18];
  char matrix[0x40];
  CutLocScene_s *scene; // 0x58
  char pad5c[0x88 - 0x5c];
  u32 flags_88;
  char pad8c[0xa8 - 0x8c];
  CutLocStates_s *locator_instance;
};
extern INSTNUGCUTSCENE *g_unk00ad7534;
void FUN_006d20a0(INSTNUGCUTSCENE *owner, i32 paused);
void FUN_006d0ba0(void *inst, void *sys, void *state, void *loc, f32 frame,
                  void *matrix, i32 paused);

// STUB: LEGOBATMAN 0x006d0a00
i32 CutTriggerHit(i32 pos0, f32 radius, i16 amount) {
  i32 pos = pos0;
  for (CutsceneEventOwner_s *owner = g_unk00ad74d4; owner != NULL;
       owner = owner->next) {
    CutsceneEvents_s *events = owner->events;
    CutsceneItems_s *items = (CutsceneItems_s *)owner->i10;
    if (owner->flags & 1)
      continue;
    for (i32 i = 0; i < events->count; i++) {
      CutsceneEvent_s *event = &events->events[i];
      u8 *state = owner->states[i];
      if ((state[3] & 1) || state[2] != 0xff)
        continue;
      switch (event->type) {
      case 2:
        if (event->item >= 0) {
          CutsceneItem_s *item = &items->items[event->item];
          if (!(item->flags & 1))
            break;
          if (item->data != NULL) {
            if (Unk006ce030(event, item->data, pos, radius) != 0) {
              *(i16 *)state += amount;
              if (*(i16 *)state >= *(i16 *)((u8 *)event + 8))
                Unk006d07b0(owner, &event->name, state, 1);
              return 1;
            }
          } else if (Unk006ce030(event, item, pos, radius) != 0) {
            *(i16 *)state += amount;
            if (*(i16 *)state >= *(i16 *)((u8 *)event + 8))
              Unk006d07b0(owner, &event->name, state, 1);
            return 1;
          }
        } else if (Unk006ce380(event, pos, radius) != 0) {
          *(i16 *)state += amount;
          if (*(i16 *)state >= *(i16 *)((u8 *)event + 8))
            Unk006d07b0(owner, &event->name, state, 1);
          return 1;
        }
        break;
      }
    }
  }
  return 0;
}

struct CutEndScene_s {
  char pad0[8];
  f32 f8;
  char padc[0x14 - 0xc];
  i32 i14;
  char pad18[4];
  void *i1c;
};
struct CutEndInst_s {
  char pad0[0x58];
  CutEndScene_s *scene;
  char pad5c[0x88 - 0x5c];
  u32 flags_88;
  u32 flags_8c;
  f32 f90;
  f32 f94;
  char pad98[4];
  u8 *p9c;
  char pada0[4];
  i32 ia4;
  void *ia8;
};
void FUN_006d0ce0(void *inst, f32 t, i32 a);
void CutSceneEndCharactersPC(void *inst, f32 frame);
void FUN_006ca890(void *a);

extern u8 g_unk029f3e01;
void instNuGCutSceneEndButNotSystems(void *cs);

// STUB: LEGOBATMAN 0x006d1200
void FUN_006d1200(CutEndInst_s *inst) {
  CutEndScene_s *scene = inst->scene;
  instNuGCutSceneEndButNotSystems(inst);
  inst->f90 = scene->f8;
  inst->flags_8c &= 0xffffffbf;
  inst->flags_88 = (inst->flags_88 & 0xfffffffd) | 0x1000;
  g_unk029f3e01 = 1;
  if (inst->flags_88 & 0x40000) {
    if (scene->i14 != 0) {
      FUN_006d0ce0(inst, (f32)(inst->scene->f8 - inst->f90), 0);
    }
    if (inst->ia4 != 0) {
      CutSceneEndCharactersPC(inst, inst->scene->f8 - inst->f90);
    }
  } else {
    if (scene->i14 != 0) {
      FUN_006d0ce0(inst, inst->f90, 0);
    }
    if (inst->ia4 != 0) {
      CutSceneEndCharactersPC(inst, inst->f90);
    }
  }
  if (inst->ia8 != NULL) {
    scene = (CutEndScene_s *)scene->i1c;
    FUN_006ca890(inst->ia8);
  }
  g_unk029f3e01 = 0;
  {
    u8 *q = inst->p9c;
    if (q != NULL && (i8)q[9] >= 0) {
      g_unk00ad7555 = 0;
    }
  }
  // prevent scene from being considered dead
  if (scene == NULL) {
    g_unk00ad7555 = 0;
  }
}

// STUB: LEGOBATMAN 0x006d1300
void FUN_006d1300(CutEndInst_s *inst) {
  inst->f90 = 1.0f;
  inst->flags_88 &= 0xffffeffd;
  inst->f94 = 1.0f;
  inst->flags_8c &= 0xffffffbf;
  CutEndScene_s *scene = inst->scene;
  if (inst->flags_88 & 0x40000) {
    if (scene->i14 != 0) {
      FUN_006d0ce0(inst, (f32)(scene->f8 - 1.0), 0);
    }
    if (inst->ia4 != 0) {
      CutSceneEndCharactersPC(inst, inst->scene->f8 - inst->f90);
    }
  } else {
    if (scene->i14 != 0) {
      FUN_006d0ce0(inst, 1.0f, 0);
    }
    if (inst->ia4 != 0) {
      CutSceneEndCharactersPC(inst, inst->f90);
    }
  }
  if (inst->ia8 != NULL) {
    scene = (CutEndScene_s *)scene->i1c;
    FUN_006ca890(inst->ia8);
  }
  u8 *q = inst->p9c;
  if (q != NULL && (i8)q[9] >= 0) {
    g_unk00ad7555 = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x006d1dc0
void CutSceneLocatorSysUpdate(INSTNUGCUTSCENE_V *instance, f32 frame,
                              i32 paused) {
  CutLocSys_s *system = instance->scene->locator_system;
  CutLocStates_s *states = instance->locator_instance;
  u32 i;
  for (i = 0; i < system->count; ++i) {
    char *locator = system->locators + i * 0x64;
    if ((*(u8 *)(locator + 0x58) & 3) == 0) {
      if ((instance->flags_88 & 0x80) != 0) {
        FUN_006d0ba0(instance, system, states->locators + i * 8, locator, frame,
                     instance->matrix, paused);
      } else {
        FUN_006d0ba0(instance, system, states->locators + i * 8, locator, frame,
                     NULL, paused);
      }
    }
  }
}

struct CutNodeView {
  CutNodeView *next;
  char pad4[0x88 - 4];
  i32 flags_88;
};
extern CutNodeView *g_cutNodeList_ad7534;
extern i32 g_cutCounter_ad754c;
extern i32 g_cutAnyFlagged_ad7540;
extern i32 g_cut_ad756c;
extern i32 g_cut_ad7570;
extern i32 g_cut_ad7574;
extern i32 g_cut_ad757c;
void FUN_006d14e0(CutNodeView *n, i32 a, i32 b, f32 f);
i32 AnyNodeFlagged(void);

// STUB: LEGOBATMAN 0x006d1e40
void FUN_006d1e40(i32 a, i32 b, f32 f) {
  CutNodeView *n = g_cutNodeList_ad7534;
  i32 c;
  g_cutCounter_ad754c = g_cutCounter_ad754c + 1;
  if (g_cutCounter_ad754c > 0xff) {
    g_cutCounter_ad754c = 1;
  }
  g_cut_ad7570 = 0;
  g_cut_ad7574 = 0;
  g_cut_ad757c = 0;
  g_cut_ad756c = 0;
  if (a == 0) {
    c = b;
  } else {
    c = 0;
  }
  for (; n != 0; n = n->next) {
    if (((n->flags_88 << 5) >> 24) != g_cutCounter_ad754c) {
      FUN_006d14e0(n, a, c, f);
    }
  }
  g_cutAnyFlagged_ad7540 = AnyNodeFlagged();
}

struct CutDtorNode_s {
  CutDtorNode_s *next; // 0x0
  CutDtorNode_s *prev; // 0x4
};
struct CutDtorSub_s {
  char pad0[0x10];
  i32 *p10;
  u16 *p14;
  u16 *p18;
  u8 *p1c;
  char pad20[4];
  i32 *p24;
};
struct CutDtorInst_s {
  CutDtorNode_s link;
  char pad8[0x58 - 8];
  CutDtorSub_s *sub58;
  CutDtorSub_s *sub5c;
  char pad60[0x88 - 0x60];
  u32 flags88;
  u32 flags8c;
  char pad90[0x9c - 0x90];
  i32 *p9c;
  i32 **pa0;
  i32 **pa4;
  i32 **pa8;
  i32 *pac;
};
struct CutDtorNodeB_s;
struct CutDtorOwner_s {
  void Release(CutDtorNodeB_s *node, i32 size, char keep);
};
extern CutDtorOwner_s *g_unk00ad7584;
void CutSceneDestroyCharactersPC(INSTNUGCUTSCENE *instance);

// STUB: LEGOBATMAN 0x006d1ee0
void FUN_006d1ee0(CutDtorInst_s *inst) {
  inst->sub58 = inst->sub5c;
  if (inst->flags88 & 2) {
    FUN_006d1200((CutEndInst_s *)inst);
  }
  if (inst->pa4 != 0) {
    CutSceneDestroyCharactersPC((INSTNUGCUTSCENE *)inst);
  }
  if (inst->link.next != 0) {
    inst->link.next->prev = inst->link.prev;
  }
  if (inst->link.prev != 0) {
    inst->link.prev->next = inst->link.next;
  } else {
    g_unk00ad7534 = (INSTNUGCUTSCENE *)inst->link.next;
  }
  if (inst->flags8c & 0x4000) {
    if (inst->p9c != 0) {
      g_unk00ad7584->Release((CutDtorNodeB_s *)inst->p9c[1],
                             *inst->sub58->p10 * 4, 0);
      g_unk00ad7584->Release((CutDtorNodeB_s *)inst->p9c, 0x10, 0);
    }
    if (inst->pa0 != 0) {
      g_unk00ad7584->Release((CutDtorNodeB_s *)*inst->pa0,
                             inst->sub58->p14[2] << 4, 0);
      g_unk00ad7584->Release((CutDtorNodeB_s *)inst->pa0, 4, 0);
    }
    if (inst->pa4 != 0) {
      g_unk00ad7584->Release((CutDtorNodeB_s *)*inst->pa4,
                             inst->sub58->p18[2] * 24, 0);
      g_unk00ad7584->Release((CutDtorNodeB_s *)inst->pa4, 4, 0);
    }
    if (inst->pa8 != 0) {
      g_unk00ad7584->Release((CutDtorNodeB_s *)*inst->pa8,
                             (u32)inst->sub58->p1c[8] * 8, 0);
      g_unk00ad7584->Release((CutDtorNodeB_s *)inst->pa8, 4, 0);
    }
    if (inst->pac != 0) {
      g_unk00ad7584->Release((CutDtorNodeB_s *)inst->pac[1],
                             *inst->sub58->p24 * 4, 0);
      g_unk00ad7584->Release((CutDtorNodeB_s *)inst->pac, 8, 0);
    }
    g_unk00ad7584->Release((CutDtorNodeB_s *)inst, 0xf8, 0);
  }
}

// STUB: LEGOBATMAN 0x006d2480
void NuGCutSceneSysRender(i32 paused) {
  INSTNUGCUTSCENE *owner;
  for (owner = g_unk00ad7534; owner != NULL; owner = owner->next) {
    FUN_006d20a0(owner, paused);
  }
}
