// batman/pc/, file unknown: NVIDIA's OpenAutomate client glue (oa*),
// linked between d3dCalls.cpp and nusound.cpp, in the Mac's order. Every
// entry point checks the init flag and forwards through the function table
// the OA runtime filled in. C++ (the Mac's static Cleanup is mangled), with
// the oa* API extern "C". Its own TU without common.h: ParseInitString
// takes an argument in ebx, which <xmmintrin.h> rules out. The globals are
// the Mac's file statics (local bss names; Opt paired by elimination).

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

typedef int oaBool;
typedef double oaFloat;
typedef char oaChar;
typedef int oaOptionDataType;
typedef int oaSignalType;
union oaValue;
struct oaCommand;

struct oaNamedOption {
  int pad0[8];
  int comparison_op; // 0x20, OA_COMP_OP_INVALID (-1) after init
  int pad24[5];
};

struct oaMessage {
  int w0;
  int w4;
};

// Table order as the Mac source lists the entry points; SendSignal last.
struct oaiFunctionTable {
  int table_size;                                        // 0x00
  int (*GetNextCommand)(struct oaCommand *command);      // 0x04
  const struct oaNamedOption *(*GetNextOption)();        // 0x08
  void (*AddOption)(const struct oaNamedOption *option); // 0x0c
  void (*AddOptionValue)(const oaChar *name, oaOptionDataType type,
                         const union oaValue *value); // 0x10
  void (*AddBenchmark)(const oaChar *name);           // 0x14
  void (*AddResultValue)(const oaChar *name, oaOptionDataType type,
                         const union oaValue *value); // 0x18
  void (*StartBenchmark)();                           // 0x1c
  void (*DisplayFrame)(oaFloat t);                    // 0x20
  void (*EndBenchmark)();                             // 0x24
  void (*AddFrameValue)(const oaChar *name, oaOptionDataType type,
                        const union oaValue *value); // 0x28
  oaBool (*SendSignal)(oaSignalType signal, struct oaMessage *message,
                       void *params); // 0x2c
};

// GLOBAL: LEGOBATMAN 0x009d6d68
static int InitFlag;
// GLOBAL: LEGOBATMAN 0x009d6d14
static oaiFunctionTable FuncTable;

struct oaVersion {
  int major;
  int minor;
  int custom;
  int build;
};

// GLOBAL: LEGOBATMAN 0x009d6d44
static oaVersion PluginVersion;
// GLOBAL: LEGOBATMAN 0x009d6d54
static oaVersion HarnessVersion;
// GLOBAL: LEGOBATMAN 0x009d6d64
static oaiFunctionTable *(*PluginInitFunc)(const oaChar *init_str,
                                           oaVersion *plugin_version,
                                           oaVersion version);
// GLOBAL: LEGOBATMAN 0x009d6d6c
static char *PluginPath;
// GLOBAL: LEGOBATMAN 0x009d6d70
static char *Opt;
// GLOBAL: LEGOBATMAN 0x009d6d74
static HMODULE PluginHandle;

static void OaError(const char *msg) { fprintf(stderr, "ERROR: %s\n", msg); }

// FUNCTION: LEGOBATMAN 0x00533490
extern "C" const struct oaNamedOption *oaGetNextOption() {
  if (!InitFlag) {
    OaError("OA not initialized.");
    return 0;
  }
  if (FuncTable.GetNextOption)
    return FuncTable.GetNextOption();
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005334d0
extern "C" void oaInitOption(struct oaNamedOption *option) {
  memset(option, 0, sizeof(*option));
  option->comparison_op = -1;
}

// FUNCTION: LEGOBATMAN 0x005334f0
extern "C" void oaAddOption(const struct oaNamedOption *option) {
  if (!InitFlag) {
    OaError("OA not initialized.");
    return;
  }
  if (FuncTable.AddOption)
    FuncTable.AddOption(option);
}

// FUNCTION: LEGOBATMAN 0x00533520
extern "C" void oaAddOptionValue(const oaChar *name, oaOptionDataType type,
                                 const union oaValue *value) {
  if (!InitFlag) {
    OaError("OA not initialized.");
    return;
  }
  if (FuncTable.AddOptionValue)
    FuncTable.AddOptionValue(name, type, value);
}

// FUNCTION: LEGOBATMAN 0x00533550
extern "C" void oaAddBenchmark(const oaChar *name) {
  if (!InitFlag) {
    OaError("OA not initialized.");
    return;
  }
  if (FuncTable.AddBenchmark)
    FuncTable.AddBenchmark(name);
}

// FUNCTION: LEGOBATMAN 0x00533580
extern "C" void oaAddResultValue(const oaChar *name, oaOptionDataType type,
                                 const union oaValue *value) {
  if (!InitFlag) {
    OaError("OA not initialized.");
    return;
  }
  if (FuncTable.AddResultValue)
    FuncTable.AddResultValue(name, type, value);
}

// FUNCTION: LEGOBATMAN 0x005335b0
extern "C" oaBool oaSendSignal(oaSignalType signal, struct oaMessage *message,
                               void *params) {
  if (!InitFlag) {
    OaError("OA not initialized.");
    return 0;
  }
  if (FuncTable.SendSignal)
    return FuncTable.SendSignal(signal, message, params);
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005335f0
extern "C" void oaInitMessage(struct oaMessage *message) {
  memset(message, 0, sizeof(*message));
}

// FUNCTION: LEGOBATMAN 0x00533600
extern "C" void oaStartBenchmark() {
  if (!InitFlag) {
    OaError("OA not initialized.");
    return;
  }
  if (FuncTable.StartBenchmark)
    FuncTable.StartBenchmark();
}

// FUNCTION: LEGOBATMAN 0x00533630
extern "C" void oaDisplayFrame(oaFloat t) {
  if (!InitFlag) {
    OaError("OA not initialized.");
    return;
  }
  if (FuncTable.DisplayFrame)
    FuncTable.DisplayFrame(t);
}

// FUNCTION: LEGOBATMAN 0x00533670
extern "C" void oaEndBenchmark() {
  if (!InitFlag) {
    OaError("OA not initialized.");
    return;
  }
  if (FuncTable.EndBenchmark)
    FuncTable.EndBenchmark();
}

// FUNCTION: LEGOBATMAN 0x005336a0
static void Cleanup() {
  if (PluginPath) {
    free(PluginPath);
    PluginPath = NULL;
  }
  if (Opt) {
    free(Opt);
    Opt = NULL;
  }
  InitFlag = 0;
  PluginInitFunc = 0;
  memset(&FuncTable, 0, sizeof(FuncTable));
  if (PluginHandle) {
    FreeLibrary(PluginHandle);
    PluginHandle = NULL;
  }
}

// FUNCTION: LEGOBATMAN 0x005339b0
extern "C" int oaGetNextCommand(struct oaCommand *command) {
  if (!InitFlag) {
    OaError("OA not initialized.");
    return 0;
  }
  int type = FuncTable.GetNextCommand(command);
  if (type == 0)
    Cleanup();
  *(int *)command = type;
  return type;
}

// Replaces every find in str with repl, into a new malloc'd string. The
// search restarts repl's length past each hit, and strcpy_s gets the whole
// buffer size: both as shipped.
// STUB: LEGOBATMAN 0x00533710
// orig keeps str in ebx and out in ebp, ours the other way round; str's home
// in ebp is why ours takes it on the stack instead of in eax. 16 spellings
// tried (size expression order, count/out/buf locals, loop forms, a second
// str copy, statement order, non-const params): none moved it.
static char *ReplaceAllUnk00533710(const char *str, const char *find,
                                   const char *repl) {
  size_t str_len = strlen(str);
  size_t find_len = strlen(find);
  size_t repl_len = strlen(repl);
  int count = 0;
  const char *p;
  for (p = strstr(str, find); p != NULL; p = strstr(p + repl_len, find))
    count++;
  size_t size = (repl_len - find_len) * count + str_len + 1;
  char *buf = (char *)malloc(size);
  char *out = buf;
  for (p = strstr(str, find); p != NULL; p = strstr(str, find)) {
    size_t n = p - str;
    memcpy(out, str, n);
    out += n;
    str = p + find_len;
    memcpy(out, repl, repl_len);
    out += repl_len;
  }
  strcpy_s(out, size, str);
  return buf;
}

// FUNCTION: LEGOBATMAN 0x00533810
static int LoadPluginUnk00533810() {
  wchar_t path[0x800];
  if (!MultiByteToWideChar(CP_UTF8, 0, PluginPath, strlen(PluginPath) + 1, path,
                           0x800)) {
    DWORD error = GetLastError();
    if (error == ERROR_INSUFFICIENT_BUFFER)
      fprintf(stderr, "OpenAutomate MultiByteToWideChar returned error: "
                      "ERROR_INSUFFICIENT_BUFFER\n");
    else if (error == ERROR_INVALID_FLAGS)
      fprintf(stderr, "OpenAutomate MultiByteToWideChar returned error: "
                      "ERROR_INVALID_FLAGS\n");
    else if (error == ERROR_INVALID_PARAMETER)
      fprintf(stderr, "OpenAutomate MultiByteToWideChar returned error: "
                      "ERROR_INVALID_PARAMETER\n");
    else if (error == ERROR_NO_UNICODE_TRANSLATION)
      fprintf(stderr, "OpenAutomate MultiByteToWideChar returned error: "
                      "ERROR_NO_UNICODE_TRANSLATION\n");
    if (strlen(PluginPath) == 0)
      fprintf(stderr, "OpenAutomate PluginPath was undefined\n");
    return 0;
  }
  PluginHandle = LoadLibraryW(path);
  if (!PluginHandle) {
    fprintf(stderr, "OpenAutomate Failed loading: '%s'\n", PluginPath);
    return 0;
  }
  PluginInitFunc =
      (oaiFunctionTable * (*)(const oaChar *, oaVersion *, oaVersion))
          GetProcAddress(PluginHandle, "oaPluginInit");
  if (!PluginInitFunc) {
    OaError("Plugin does not have the correct entry point.");
    return 0;
  }
  return 1;
}

// Splits "path;init" (with %20 decoded) into the two buffers. The decoded
// copy leaks.
// STUB: LEGOBATMAN 0x00533a00
// Matches (init_str in eax, path in ebx) except the ReplaceAll call, which
// waits on ReplaceAllUnk00533710's convention.
static int ParseInitStringUnk00533a00(const char *init_str, char *path,
                                      char *rest) {
  char *s = ReplaceAllUnk00533710(init_str, "%20", " ");
  size_t i;
  for (i = 0; s[i] != 0 && s[i] != ';'; i++)
    ;
  strncpy(path, s, i);
  path[i] = 0;
  if (s[i] == ';') {
    strcpy(rest, s + i + 1);
    return 1;
  }
  rest[0] = 0;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00533a80
// InitFlag is stored before the copy-out: the other order shares one
// `mov eax, 1` between the store and the return.
extern "C" oaBool oaInit(const oaChar *init_str, oaVersion *version) {
  if (InitFlag) {
    OaError("oaInit() called more than once.");
    Cleanup();
    return 0;
  }
  size_t len = strlen(init_str) + 1;
  PluginPath = (char *)malloc(len);
  Opt = (char *)malloc(len);
  if (!ParseInitStringUnk00533a00(init_str, PluginPath, Opt)) {
    OaError("Couldn't parse initialization string.");
    Cleanup();
    return 0;
  }
  PluginInitFunc = NULL;
  memset(&FuncTable, 0, sizeof(FuncTable));
  if (!LoadPluginUnk00533810()) {
    OaError("Couldn't load the plugin.");
    Cleanup();
    return 0;
  }
  HarnessVersion.major = 0;
  HarnessVersion.minor = 5;
  HarnessVersion.custom = 0;
  HarnessVersion.build = 7;
  oaiFunctionTable *table = PluginInitFunc(Opt, &PluginVersion, HarnessVersion);
  if (PluginVersion.major != 0) {
    OaError("Plugin version mismatch.");
    Cleanup();
    return 0;
  }
  if (!table || !table->GetNextCommand) {
    OaError("Plugin is misconfigured.");
    Cleanup();
    return 0;
  }
  memcpy(&FuncTable, table,
         table->table_size > sizeof(FuncTable) ? sizeof(FuncTable)
                                               : table->table_size);
  InitFlag = 1;
  *version = HarnessVersion;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00533c40
void Unk_00533c40(void) {}

// FUNCTION: LEGOBATMAN 0x00533c60
void Unk_00533c60(void) {}
