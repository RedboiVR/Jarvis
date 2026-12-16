// JARVIS model declaration file.

#ifndef MODEL
#define MODEL

#include "j_memory.h"
#include "j_status.h"
#include <stddef.h>

// not used but i could not care less so far
typedef struct {
    void** values;
    size_t count;
    size_t cap;
} JARVIS_RETURN_VALUES;

typedef enum {
    not_doing,                 // jarvis is not doing anything
    automatically_doing,       // jarvis is doing this with no request
    doing_under_permission,    // jarvis will ask before doing this
    manually_doing             // jarvis must be commanded to do this
} JARVIS_PERMISSION;

typedef enum {
    not_active,                // jarvis is not active (or he's slacking)
    reviewing_command,         // jarvis is thinking about your command
    doing_command,             // jarvis is doing a command
    doing_query_about_command, // jarvis is questioning your command
    talking_to_host            // jarvis is talking to the host       
} JARVIS_ACTIVITY;

// layer typedefs
typedef float* layer;
typedef layer* bunch_of_layers;

typedef struct {
    size_t layer_count;
    size_t* layer_sizes;
} JARVIS_STRUCTURE;

typedef struct {
    bunch_of_layers layers;
    float* weights;
    float* biases;
} JARVIS_PARAMETERS;

typedef struct JARVIS_STATE {
    // constructor reporter
    const JARVIS_RETURN_STATUS reporter;

    // network thingies
    JARVIS_STRUCTURE structure;
    JARVIS_PARAMETERS parameters;

    // layers
    layer                      inputs;
    bunch_of_layers            hidden_layers;
    layer                      outputs;

    // layer count
    size_t                     input_count;
    size_t                     hidden_layers_count;
    size_t                     neurons_per_hidden;
    size_t                     output_count;

    // actual state
    JARVIS_PERMISSION          permission;
    JARVIS_ACTIVITY            activity;
    JARVIS_MEMORY              memory;
    void*                      values;
} JARVIS_STATE;

JARVIS_STATE init(size_t inputs, size_t hidden, size_t per_hidden, size_t outs);

layer get_outputs(const JARVIS_STATE* state);

JARVIS_RETURN_STATUS kill_jarvis(JARVIS_STATE* model);

#endif