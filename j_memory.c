#include "j_model.h"
#include "j_memory.h"
#include <stdlib.h>
#include <string.h>

JARVIS_RETURN_STATUS j_memory_add_chat(JARVIS_STATE* state, string chat){
    if (state == NULL || chat == NULL) return Failure;

    JARVIS_MEMORY *memory = &state->memory;

    if (memory->count >= memory->cap) {
        size_t new_cap = (memory->cap == 0) ? 4 : memory->cap * 2;
        string* new_chats = realloc(
            memory->chats,
            new_cap * sizeof(string)
        );
        if (new_chats == NULL) return Failure;

        memory->chats = new_chats;
        memory->cap = new_cap;
    }

    // to account for the null terminator that strlen for some
    // ungodly reason leaves out
    string chat_copy = malloc(strlen(chat) + 1);

    if (chat_copy == NULL) return Failure;

    memcpy(chat_copy, chat, strlen(chat) + 1);
    
    memory->chats[memory->count] = chat_copy;
    memory->count++;

    return Successful;
}

JARVIS_RETURN_STATUS j_memory_clear(JARVIS_STATE* state){
    if (state == NULL) return Failure;

    JARVIS_MEMORY* memory = &state->memory;

    for (size_t i=0; i<memory->count; i++) {
        free(memory->chats[i]);
        memory->chats[i] = NULL;
    }
    free(memory->chats);
    memory->chats = NULL;
    memory->count = 0;
    memory->cap = 0;

    return Successful;
}
