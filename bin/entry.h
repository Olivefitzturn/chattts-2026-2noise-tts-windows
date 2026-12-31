#ifndef PL_ENTRY_H_51078A24
#define PL_ENTRY_H_51078A24

#include <stdint.h>
#include <stddef.h>

#define PL_BUILD "chattts-2026-e400facd"
#define PL_VER "0.2.5"

struct pl_module;

int pl_init(void);
void pl_cleanup(void);
const char *pl_version(void);

#endif
