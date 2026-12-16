#include <string.h>
// gameapi/gizflow_unk.cpp: gizmo flow box script parsers (saga
// legoapi/gizmo/base/gizflow.cpp); file name unproven.

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include <stddef.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00653460
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

typedef struct nufpar_s {
  u8 pad0[0x910];
  char *word_buf; // 0x910
} NUFPAR;

i32 NuFParGetWord(NUFPAR *parser);
i32 NuFParGetInt(NUFPAR *parser);
f32 NuFParGetFloat(NUFPAR *parser);
void NuStrNCpy(char *dst, const char *src, i32 n);

struct GIZMOSYS_s;
i32 GizmoGetTypeIDByName(GIZMOSYS_s *gizmo_sys, char *name);

struct GIZFLOW_s {
  GIZMOSYS_s *gizmo_sys;
};

struct FLOWBOX_s {
  u8 pad0[3];
  u8 type;       // 0x3
  u8 runtime_id; // 0x4
  u8 pad5[0xa - 0x5];
  u16 state_flags; // 0xa
  union {
    u8 *condition_data;              // 0xc
    struct FLOWBOXACTION_s *actions; // 0xc
  };
};

struct FLOWCONDITIONTYPE {
  i32 type;
  char *name;
  void (*load)(NUFPAR *parser);
};

// GLOBAL: LEGOBATMAN 0x00ad1a79
static i8 load_t_randomTime;
// GLOBAL: LEGOBATMAN 0x00ad1a7c
static i32 load_r_noutputs;
// GLOBAL: LEGOBATMAN 0x00ad1a80
static char load_gizmoname[32];
// GLOBAL: LEGOBATMAN 0x00ad1ab4
static u16 load_g_flags;
// GLOBAL: LEGOBATMAN 0x00ad1ab8
static i32 load_r_outputChance[8];
// GLOBAL: LEGOBATMAN 0x00ad1ad8
static char load_name[32];
// GLOBAL: LEGOBATMAN 0x00ad1af8
static i32 load_numgizmos;
// GLOBAL: LEGOBATMAN 0x00ad1afc
static i32 load_conditiontype;
// GLOBAL: LEGOBATMAN 0x00ad1b00
static f32 load_t_time;
// GLOBAL: LEGOBATMAN 0x00ad1bc8
static i32 load_gizmotype;
// GLOBAL: LEGOBATMAN 0x00ad1bd8
static GIZFLOW_s *load_gizflow;
// GLOBAL: LEGOBATMAN 0x00ad1be0
static FLOWBOX_s *load_flowbox;
// GLOBAL: LEGOBATMAN 0x00966e48
extern FLOWCONDITIONTYPE ConditionTypes[];

struct FLOWREMAP {
  i16 parents[16];       // 0x00
  i16 children[32];      // 0x20
  u8 parent_outputs[16]; // 0x60
};

// GLOBAL: LEGOBATMAN 0x00ad1ab0
static FLOWREMAP *remap;
// GLOBAL: LEGOBATMAN 0x00ad1b04
static i32 numRemaps;
// GLOBAL: LEGOBATMAN 0x00ad1be4
static i32 load_nparents;
// GLOBAL: LEGOBATMAN 0x00ad1be8
static i32 load_nchildren;

#define LOG_INFO_IF(...)

// TCS layout, from saga-pc legoapi/gizmo/base/gizmo.h
typedef void (*GIZACTIONFN)(struct GIZFLOW *, struct FLOWBOX *, char **, i32);

// TCS layout, from saga-pc legoapi/gizmo/base/gizmo.h
typedef struct GIZACTIONDEF { // size 0x8
  const char *name;           // 0x0
  GIZACTIONFN action_fn;      // 0x4
} GIZACTIONDEF;

// TCS layout, from saga-pc legoapi/core/input/timer.h
typedef struct TIMER_s {        // size 0x10
  f32 time_elapsed;             // 0x0
  f32 last_time_elapsed;        // 0x4
  f32 time_elapsed_mod_seconds; // 0x8
  u32 update_count;             // 0xc
} TIMER;

// TCS layout, from saga-pc legoapi/gizmo/base/gizflow.h
typedef struct FLOWBOXACTION {     // size 0x10
  struct FLOWBOXACTION *next;      // 0x0
  char **parameters;               // 0x4
  i32 parameter_count;             // 0x8
  struct GIZACTIONDEF *definition; // 0xc
} FLOWBOXACTION;

// TCS layout, from saga-pc legoapi/gizmo/base/gizflow.h
struct FLOWBOX {        // size 0x20
  u8 parent_count;      // 0x00
  u8 loop_parent_count; // 0x01
  u8 child_count;       // 0x02
  u8 type;              // 0x03

  union { // size 0x4
    i32 runtime_id;

    struct {                          // size 0x4
      u8 ai_trigger_group;            // 0x04
      u8 unknown_05_trigger_group[3]; // 0x05
    };
  }; // 0x04

  u8 last_process_frame; // 0x08
  u8 loop_checksum;      // 0x09

  union { // size 0x2
    u16 state_flags;

    struct {                     // size 0x2
      u16 enabled : 1;           // 0x0a:0
      u16 finished : 1;          // 0x0a:1
      u16 start_invisible : 1;   // 0x0a:2
      u16 end_invisible : 1;     // 0x0a:3
      u16 end_deactivated : 1;   // 0x0a:4
      u16 latched : 1;           // 0x0a:5
      u16 reverse : 1;           // 0x0a:6
      u16 reverse_invisible : 1; // 0x0a:7
      u16 triggered : 1;         // 0x0a:8
      u16 monitor_inputs : 1;    // 0x0a:9
      u16 output_state : 1;      // 0x0a:10
    };
  }; // 0x0a

  void *data;         // 0x0c
  FLOWBOX **parents;  // 0x10
  FLOWBOX **children; // 0x14
  u8 *output_indices; // 0x18
  char *name;         // 0x1c
};

// TCS layout, from saga-pc legoapi/gizmo/base/gizactions.h
typedef struct GIZFLOW {     // size 0x10
  void *gizmo_sys;           // 0x0
  i32 flowbox_count;         // 0x4
  struct FLOWBOX *flowboxes; // 0x8
  u8 frame;                  // 0xc
  u8 pointers_need_reset;    // 0xd
} GIZFLOW;

extern TIMER GameTimer;

// FUNCTION: LEGOBATMAN 0x006536c0
i32 LoopCountLoopingInputsEx(FLOWBOX *root, FLOWBOX *box, i32 count,
                             u8 checksum) {
  if (box == root) {
    box->loop_checksum--;
    return count + 1;
  }
  for (i32 i = 0; i < box->child_count; i++) {
    FLOWBOX *child = box->children[i];
    if (child->loop_checksum != checksum) {
      child->loop_checksum = checksum;
      count = LoopCountLoopingInputsEx(root, box->children[i], count, checksum);
    }
  }
  return count;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/gizflow.cpp
// STUB: LEGOBATMAN 0x00653720
i32 LoopCountLoopingInputs(FLOWBOX *loop, u8 checksum) {
  i32 count = 0;
  i32 i;
  for (i = 0; i < loop->child_count; ++i) {
    count = LoopCountLoopingInputsEx(loop, loop->children[i], count, checksum);
  }
  return count;
}

struct FLOWBOXGIZMO {
  void *gizmo;
  char *name;
};
struct FLOWBOXGIZMODATA {
  i32 gizmo_count;
  i32 pad4;
  FLOWBOXGIZMO **gizmos;
};
void GizmoActivate(void *gizmo_sys, void *gizmo, i32 active, i32 b);

// FUNCTION: LEGOBATMAN 0x00653750
void ResetForLoopEx(GIZFLOW *flow, FLOWBOX *root, FLOWBOX *box, i32 checksum) {
  FLOWBOXGIZMODATA *data;
  i32 i;

  if (box == root || box->loop_checksum == checksum) {
    return;
  }
  box->loop_checksum = checksum;
  if (box->type == 0 && (box->state_flags & 0x1000) == 0 && box->data != NULL) {
    data = (FLOWBOXGIZMODATA *)box->data;
    for (i = 0; i < data->gizmo_count; ++i) {
      GizmoActivate(flow->gizmo_sys, data->gizmos[i]->gizmo, 0, 1);
    }
  }
  for (i = 0; i < box->child_count; ++i) {
    ResetForLoopEx(flow, root, box->children[i], checksum);
  }
}

#define FLOWBOX_REVERSE 0x40
#define FLOWBOX_REVERSE_INVISIBLE 0x80
#define FLOWBOX_ENABLED 1
#define FLOWBOX_END_INVISIBLE 8
#define FLOWBOX_END_DEACTIVATED 0x10
void GizmoSetVisibility(void *gizmo_sys, void *gizmo, i32 visible, i32 b);
// FUNCTION: LEGOBATMAN 0x00653af0
extern "C" void CheckIfParentsFinished(GIZFLOW *system, FLOWBOX *box) {
  i32 i;
  for (i = 0; i < box->parent_count; ++i) {
    FLOWBOX *parent = box->parents[i];
    u32 flags = parent->state_flags;
    i32 child_index;
    i32 finished;
    if ((flags & 0x20) == 0) {
      continue;
    }
    finished = 1;
    for (child_index = 0; child_index < parent->child_count; ++child_index) {
      u32 child_flags;
      if (!finished) {
        break;
      }
      child_flags = parent->children[child_index]->state_flags;
      if ((child_flags & (FLOWBOX_REVERSE | FLOWBOX_REVERSE_INVISIBLE)) == 0) {
        if ((child_flags & FLOWBOX_ENABLED) != 0 &&
            parent->children[child_index] != box) {
          finished = 0;
        }
      } else if ((child_flags & 2) == 0 || (child_flags & 0x100) != 0) {
        finished = 0;
      }
    }
    if (!finished) {
      continue;
    }
    if ((flags & FLOWBOX_END_INVISIBLE) != 0) {
      FLOWBOXGIZMODATA *data = (FLOWBOXGIZMODATA *)parent->data;
      i32 j;
      for (j = 0; j < data->gizmo_count; ++j) {
        GizmoSetVisibility(system->gizmo_sys, data->gizmos[j]->gizmo, 0, 1);
      }
    } else if ((flags & FLOWBOX_END_DEACTIVATED) != 0) {
      FLOWBOXGIZMODATA *data = (FLOWBOXGIZMODATA *)parent->data;
      i32 j;
      for (j = 0; j < data->gizmo_count; ++j) {
        GizmoActivate(system->gizmo_sys, data->gizmos[j]->gizmo, 0, 1);
      }
    }
    flags = parent->state_flags;
    if ((flags & FLOWBOX_REVERSE) != 0) {
      parent->state_flags = flags & 0xfeff;
      CheckIfParentsFinished(system, parent);
    }
    parent->state_flags &= 0xffdf;
  }
}

// from saga-pc legoapi/gizflow.cpp
// FUNCTION: LEGOBATMAN 0x00653ce0
void PerformActionFlowBox(GIZFLOW *system, FLOWBOX *box) {
  FLOWBOXACTION *action;
  if (box == NULL || box->type != 2) {
    return;
  }
  for (action = (FLOWBOXACTION *)box->data; action != NULL;
       action = action->next) {
    if (action->definition != NULL && action->definition->action_fn != NULL) {
      LOG_INFO_IF(GameTimer.update_count < 2,
                  "Giz action before: definition=%p function=%p",
                  action->definition, (void *)action->definition->action_fn);
      action->definition->action_fn(system, box, action->parameters,
                                    action->parameter_count);
      LOG_INFO_IF(GameTimer.update_count < 2,
                  "Giz action after: system=%p box=%p", system, box);
    }
  }
}

// from saga-pc legoapi/gizflow.cpp
// FUNCTION: LEGOBATMAN 0x00653d30
i32 CheckOutputActionFlowBox(GIZFLOW *system, FLOWBOX *box, u8 output) {
  return box->finished;
}

// FUNCTION: LEGOBATMAN 0x00654020
void xParent_Col(NUFPAR *parser) {
  if (load_nparents < 16) {
    remap[numRemaps].parents[load_nparents] = NuFParGetInt(parser);
    remap[numRemaps].parent_outputs[load_nparents++] = NuFParGetInt(parser);
  }
}

// FUNCTION: LEGOBATMAN 0x00654090
void xChild_Col(NUFPAR *parser) {
  if (load_nchildren < 32)
    remap[numRemaps].children[load_nchildren++] = NuFParGetInt(parser);
}

// GLOBAL: LEGOBATMAN 0x00ad1b88
static i32 load_parents[16];
// GLOBAL: LEGOBATMAN 0x00ad1aa0
static u8 load_parent_output_ix[16];
// GLOBAL: LEGOBATMAN 0x00ad1b08
static i32 load_children[32];

// FUNCTION: LEGOBATMAN 0x006540e0
static void remapParent(i32 id) {
  i32 slot = -1 - id;
  for (i32 i = 0; load_nparents < 16; ++i) {
    i16 parent = remap[slot].parents[i];
    if (parent == id)
      break;
    if (parent < 0) {
      remapParent(parent);
    } else {
      load_parents[load_nparents] = parent;
      load_parent_output_ix[load_nparents] = remap[slot].parent_outputs[i];
      ++load_nparents;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00654160
static void remapChildren(i32 id) {
  i32 slot = -1 - id;
  for (i32 i = 0; load_nchildren < 32; ++i) {
    i16 child = remap[slot].children[i];
    if (child == id)
      break;
    if (child < 0)
      remapChildren(child);
    else
      load_children[load_nchildren++] = child;
  }
}

// FUNCTION: LEGOBATMAN 0x006543d0
void xParent(NUFPAR *parser) {
  if (load_nparents < 16) {
    i32 parent = NuFParGetInt(parser);
    if (parent < 0) {
      NuFParGetInt(parser);
      remapParent(parent);
    } else {
      load_parents[load_nparents] = parent;
      load_parent_output_ix[load_nparents] = NuFParGetInt(parser);
      ++load_nparents;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00654430
void xChild(NUFPAR *parser) {
  if (load_nchildren < 32) {
    i32 child = NuFParGetInt(parser);
    if (child < 0)
      remapChildren(child);
    else
      load_children[load_nchildren++] = child;
  }
}

// FUNCTION: LEGOBATMAN 0x006547d0
void xGizmoType(NUFPAR *parser) {
  NuFParGetWord(parser);
  if (parser->word_buf != 0)
    load_gizmotype =
        GizmoGetTypeIDByName(load_gizflow->gizmo_sys, parser->word_buf);
}

// FUNCTION: LEGOBATMAN 0x00654800
void xGizmoName(NUFPAR *parser) {
  NuFParGetWord(parser);
  if (parser->word_buf != 0)
    NuStrNCpy(load_gizmoname, parser->word_buf, 32);
}

// FUNCTION: LEGOBATMAN 0x00654830
void xStartInvis(NUFPAR *parser) { load_g_flags |= 1; }

// FUNCTION: LEGOBATMAN 0x00654840
void xEndDeact(NUFPAR *parser) { load_g_flags |= 8; }

// FUNCTION: LEGOBATMAN 0x00654850
void xEndInvis(NUFPAR *parser) { load_g_flags |= 2; }

// FUNCTION: LEGOBATMAN 0x00654860
void xReverse(NUFPAR *parser) { load_g_flags |= 4; }

// FUNCTION: LEGOBATMAN 0x00654870
void xReverseInvis(NUFPAR *parser) { load_g_flags |= 0x80; }

// FUNCTION: LEGOBATMAN 0x00654880
void xNotFreeplay(NUFPAR *parser) { load_g_flags |= 0x40; }

// FUNCTION: LEGOBATMAN 0x00654890
void xNotStoryMode(NUFPAR *parser) { load_g_flags |= 0x20; }

// FUNCTION: LEGOBATMAN 0x006548a0
void xOutputOnly(NUFPAR *parser) { load_g_flags = 0x10; }

// FUNCTION: LEGOBATMAN 0x006548b0
void xGizTimer(NUFPAR *parser) { load_t_time = NuFParGetFloat(parser); }

// FUNCTION: LEGOBATMAN 0x006548d0
void xGizRandomTime(NUFPAR *parser) { load_t_randomTime = 1; }

// FUNCTION: LEGOBATMAN 0x006548e0
void xRand_NumOutputs(NUFPAR *parser) {
  load_r_noutputs = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x00654900
void xRand_OutputChance(NUFPAR *parser) {
  i32 index = NuFParGetInt(parser);
  load_r_outputChance[index] = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x00654930
void xName(NUFPAR *parser) {
  NuFParGetWord(parser);
  if (parser->word_buf != 0)
    NuStrNCpy(load_name, parser->word_buf, 32);
}

// FUNCTION: LEGOBATMAN 0x00654960
void xNumGizmos(NUFPAR *parser) { load_numgizmos = NuFParGetInt(parser); }

// FUNCTION: LEGOBATMAN 0x00654980
void xAIAssistID(NUFPAR *parser) {
  load_flowbox->runtime_id = NuFParGetInt(parser);
}

i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParInterpretWord(NUFPAR *parser);
i32 NuFParPushCom(NUFPAR *parser, void *commands);
void NuFParPopCom(NUFPAR *parser);
void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *end, i32 size);

// GLOBAL: LEGOBATMAN 0x00ad1a78
static i8 load_conditionParam;
// GLOBAL: LEGOBATMAN 0x00ad1bd0
static VARIPTR *load_buff;
// GLOBAL: LEGOBATMAN 0x00ad1bd4
static VARIPTR *load_endbuff;
// GLOBAL: LEGOBATMAN 0x00966fa0
extern u8 cfgtab_Condition[];

// TCS layout, from saga-pc legoapi/gizmo/base/gizflow.h
typedef struct FLOWBOXCONDITION { // size 0x2
  u8 operation;                   // 0x0
  u8 threshold;                   // 0x1
} FLOWBOXCONDITION;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/gizflow.cpp
// FUNCTION: LEGOBATMAN 0x006549c0
extern "C" void GizFlow_LoadCondition(void) {
  FLOWBOXCONDITION *condition =
      (FLOWBOXCONDITION *)GizmoBufferAlloc(load_buff, load_endbuff, 4);
  if (condition != NULL) {
    condition->operation = load_conditiontype;
    condition->threshold = load_conditionParam;
  }
}

// FUNCTION: LEGOBATMAN 0x006549f0
void xCondition(NUFPAR *parser) {
  if (load_flowbox == 0)
    return;
  load_flowbox->type = 1;
  load_conditiontype = -1;
  load_conditionParam = -1;
  NuStrCpy(load_gizmoname, "");
  NuFParPushCom(parser, cfgtab_Condition);
  while (NuFParGetLine(parser)) {
    NuFParGetWord(parser);
    if (NuStrICmp(parser->word_buf, "}") == 0)
      break;
    NuFParInterpretWord(parser);
  }
  NuFParPopCom(parser);
  if (load_conditiontype >= 0) {
    u8 *condition = (u8 *)GizmoBufferAlloc(load_buff, load_endbuff, 4);
    if (condition != 0) {
      condition[0] = load_conditiontype;
      condition[1] = load_conditionParam;
    }
    load_flowbox->condition_data = condition;
  }
}

// FUNCTION: LEGOBATMAN 0x00654ac0
void xConditionType(NUFPAR *parser) {
  i32 index = 0;
  NuFParGetWord(parser);
  for (FLOWCONDITIONTYPE *type = ConditionTypes; type->type != -1;
       type++, index++) {
    if (load_conditiontype != -1)
      break;
    if (NuStrICmp(type->name, parser->word_buf) == 0) {
      void (*load)(NUFPAR *) = type->load;
      load_conditiontype = index;
      if (load != 0)
        load(parser);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00654b30
void xMonitorInputs(NUFPAR *parser) { load_flowbox->state_flags |= 0x200; }

struct FLOWBOXACTION_s;
int NuStrCmp(const char *a, const char *b);

struct GIZACTIONDEFN_s {
  char *name; // 0x0
  u8 pad4[4];
  void (*load)(GIZFLOW_s *gizflow, FLOWBOX_s *flowbox, char **parameters,
               i32 parameter_count); // 0x8
};

struct FLOWBOXACTION_s {
  FLOWBOXACTION_s *next;       // 0x0
  char **parameters;           // 0x4
  i32 parameter_count;         // 0x8
  GIZACTIONDEFN_s *definition; // 0xc
};

// GLOBAL: LEGOBATMAN 0x00ad1bcc
static GIZACTIONDEFN_s *gizactiondefs;

// keyword "Action" in table 0x00966ec8
// STUB: LEGOBATMAN 0x00654bc0
// close: logic and layout line up; orig keeps previous in esi and the word
// pointer in ebx, ours keeps a zero in edi and previous on the stack.
void xAction(NUFPAR *parser) {
  FLOWBOXACTION_s *previous = NULL;
  char parameters[16][64];
  if (load_flowbox == NULL)
    return;
  load_flowbox->type = 2;
  while (NuFParGetLine(parser)) {
    NuFParGetWord(parser);
    if (NuStrICmp(parser->word_buf, "}") == 0)
      break;
    GIZACTIONDEFN_s *definition = gizactiondefs;
    char *word = parser->word_buf;
    if (definition == NULL)
      continue;
    for (; definition->name != NULL; definition++) {
      if (NuStrICmp(word, definition->name) != 0)
        continue;
      FLOWBOXACTION_s *action = (FLOWBOXACTION_s *)GizmoBufferAlloc(
          load_buff, load_endbuff, sizeof(FLOWBOXACTION_s));
      if (action == NULL)
        break;
      action->next = NULL;
      action->parameters = NULL;
      action->parameter_count = 0;
      action->definition = NULL;
      if (previous != NULL)
        previous->next = action;
      else
        load_flowbox->actions = action;
      action->definition = definition;
      i32 count = 0;
      while (NuFParGetWord(parser)) {
        if (NuStrCmp(parser->word_buf, "\\") == 0)
          NuFParGetLine(parser);
        else
          NuStrCpy(parameters[count++], parser->word_buf);
      }
      if (count != 0) {
        action->parameters = (char **)GizmoBufferAlloc(load_buff, load_endbuff,
                                                       count * sizeof(char *));
        if (action->parameters != NULL) {
          action->parameter_count = count;
          for (i32 i = 0; i < count; ++i) {
            char **destination = &action->parameters[i];
            VARIPTR *end = load_endbuff;
            VARIPTR *buffer = load_buff;
            char *str = parameters[i];
            char *parameter = NULL;
            if (str != NULL) {
              i32 length = NuStrLen(str);
              if (length != 0) {
                parameter = (char *)GizmoBufferAlloc(buffer, end, length + 1);
                NuStrCpy(parameter, str);
              }
            }
            *destination = parameter;
          }
        }
        if (definition->load != NULL)
          definition->load(load_gizflow, load_flowbox, action->parameters,
                           action->parameter_count);
      }
      previous = action;
      break;
    }
  }
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_gizflow_unk(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
}

#define FLOWBOX_ENABLED 0x1

void ProcessFlowBox(struct GIZFLOW *system, FLOWBOX *box, u8 output);

typedef struct FLOWBOX_CALLBACKS {
  void (*reset)(struct GIZFLOW *, FLOWBOX *);
  i32 (*process)(struct GIZFLOW *, FLOWBOX *, u8);
  i32 (*check_output)(struct GIZFLOW *, FLOWBOX *, u8);
} FLOWBOX_CALLBACKS;

extern const FLOWBOX_CALLBACKS flowbox_callbacks[3];
struct GIZVIEW {
  u8 pad0[6];
  u8 type_id;
};
void *GizmoFindByName(void *gizmo_sys, i32 type_id, char *name);
void GizmoSetVisibility(void *gizmo_sys, void *gizmo, i32 visible, i32 b);

// FUNCTION: LEGOBATMAN 0x00654e20
void SetGizActionDefs(GIZACTIONDEFN_s *defs) { gizactiondefs = defs; }

// FUNCTION: LEGOBATMAN 0x00655000
void ResetGizFlowPointers(GIZFLOW *system) {
  FLOWBOX *box;
  i32 i;
  if (system == NULL || system->flowbox_count == 0) {
    return;
  }
  box = system->flowboxes;
  for (i = 0; i < system->flowbox_count; ++i, ++box) {
    FLOWBOXGIZMODATA *data;
    i32 j;
    if (box->type != 0) {
      continue;
    }
    data = (FLOWBOXGIZMODATA *)box->data;
    for (j = 0; j < data->gizmo_count; ++j) {
      if (data->gizmos[j]->gizmo != NULL) {
        data->gizmos[j]->gizmo = GizmoFindByName(
            system->gizmo_sys, ((GIZVIEW *)data->gizmos[j]->gizmo)->type_id,
            data->gizmos[j]->name);
      } else {
        void *found =
            GizmoFindByName(system->gizmo_sys, -1, data->gizmos[j]->name);
        data->gizmos[j]->gizmo = found;
        if (data->gizmos[j]->gizmo != NULL && !box->enabled) {
          if (flowbox_callbacks[box->type].reset != NULL) {
            flowbox_callbacks[box->type].reset(system, box);
          }
          if ((box->state_flags & 1) == 0 && (box->state_flags & 4) != 0 &&
              box->type == 0) {
            GizmoSetVisibility(system->gizmo_sys, data->gizmos[j]->gizmo, 0, 1);
          }
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00655110
void FUN_00655110(char *src, unsigned int *dst) {
  if (src == 0)
    return;
  if (dst == 0)
    return;
  memset(dst, 0, 0x194);
  dst[0] = 1;
  struct E {
    char pad[10];
    char f[22];
  };
  E *base = *(E **)(src + 8);
  for (int i = 0; i < *(int *)(src + 4); i++) {
    char *p = base[i].f;
    int w = i / 32;
    unsigned int bit = 1 << (i & 31);
    if (p[0] & 1)
      dst[1 + w] |= bit;
    if (p[1] & 1)
      dst[0x15 + w] |= bit;
    if (p[0] & 2)
      dst[0x29 + w] |= bit;
    if (p[0] & 0x20)
      dst[0x3d + w] |= bit;
    if (*(unsigned short *)p & 0x400)
      dst[0x51 + w] |= bit;
  }
}

// from saga-pc legoapi/gizflow.cpp
// FUNCTION: LEGOBATMAN 0x00655550
void ProcessGizFlow(GIZFLOW *system, f32 delta_time) {
  FLOWBOX *box;
  i32 i;
  if (system == NULL) {
    return;
  }
  ++system->frame;
  box = system->flowboxes;
  for (i = 0; i < system->flowbox_count; ++i, ++box) {
    if (box->last_process_frame != system->frame &&
        ((box->state_flags & FLOWBOX_ENABLED) != 0 ||
         (box->state_flags & 0x100) != 0)) {
      ProcessFlowBox(system, box, system->frame);
    }
    box->last_process_frame = system->frame;
  }
}

// from saga-pc legoapi/gizflow.cpp
// FUNCTION: LEGOBATMAN 0x006555b0
FLOWBOX *FlowBoxFindByName(GIZFLOW *system, char *name) {
  i32 i;
  if (system == NULL || name == NULL) {
    return NULL;
  }
  for (i = 0; i < system->flowbox_count; ++i) {
    if (NuStrICmp(system->flowboxes[i].name, name) == 0) {
      return &system->flowboxes[i];
    }
  }
  return NULL;
}

extern i32 FreePlay;
#define FLOWBOX_OUTPUT_ONLY 0x1000
#define FLOWBOX_STORY 0x4000
#define FLOWBOX_FREEPLAY 0x2000
// FUNCTION: LEGOBATMAN 0x00655610
i32 ProcessGizmoFlowBox(GIZFLOW *system, FLOWBOX *box, u8 frame) {
  FLOWBOXGIZMODATA *data;
  u32 flags;
  i32 i;
  if (box->parent_count != 0) {
    FLOWBOX **parents = box->parents;
    u8 *outputs = box->output_indices;
    for (i = 0; i < box->parent_count; ++i, ++parents, ++outputs) {
      FLOWBOX *parent = *parents;
      if (!flowbox_callbacks[parent->type].check_output(system, parent,
                                                        *outputs)) {
        return 0;
      }
    }
  }
  CheckIfParentsFinished(system, box);
  flags = box->state_flags;
  if ((flags & FLOWBOX_OUTPUT_ONLY) != 0 ||
      ((flags & FLOWBOX_STORY) == 0 && FreePlay == 0) ||
      ((flags & FLOWBOX_FREEPLAY) == 0 && FreePlay != 0)) {
    return 1;
  }
  data = (FLOWBOXGIZMODATA *)box->data;
  for (i = 0; i < data->gizmo_count; ++i) {
    GizmoActivate(system->gizmo_sys, data->gizmos[i]->gizmo, 1, 1);
  }
  return 1;
}

// from saga-pc legoapi/gizflow.cpp
// FUNCTION: LEGOBATMAN 0x006556e0
i32 ProcessActionFlowBox(GIZFLOW *system, FLOWBOX *box, u8 frame) {
  i32 i;
  if (box->parent_count != 0) {
    FLOWBOX **parents = box->parents;
    u8 *outputs = box->output_indices;
    for (i = 0; i < box->parent_count; ++i, ++parents, ++outputs) {
      FLOWBOX *parent = *parents;
      if (!flowbox_callbacks[parent->type].check_output(system, parent,
                                                        *outputs)) {
        return 0;
      }
    }
  }
  PerformActionFlowBox(system, box);
  return 1;
}
