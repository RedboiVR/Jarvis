#ifndef MEMORY
#define MEMORY

#include "j_model.h"
#include "j_status.h"

typedef char* string;
typedef string* memory;

typedef struct {
    memory chats;
    size_t count;
    size_t cap;
} JARVIS_MEMORY;

JARVIS_RETURN_STATUS j_memory_add_chat(JARVIS_STATE* state, string chat);

JARVIS_RETURN_STATUS j_memory_clear(JARVIS_STATE* state);

#endif