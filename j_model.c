#include "j_model.h"
#include <stdlib.h>

JARVIS_STATE init(size_t inputs, size_t hidden, size_t per_hidden, size_t outs){
    layer input = NULL;
    layer output = NULL;

    input = malloc(inputs * sizeof(float));
    output = malloc(outs * sizeof(float));

    if (input == NULL || output == NULL) {
        free(input);
        free(output);

        return (JARVIS_STATE){
            .reporter = Failure
        };
    }

    bunch_of_layers hidden_l = NULL;
    hidden_l = calloc(hidden, sizeof(layer));
    if (hidden_l == NULL) {
        free(input);
        free(output);
        
        return (JARVIS_STATE){
            .reporter = Failure
        };
    } 
    for (size_t i=0; i<hidden; i++) {
        layer current = calloc(per_hidden, sizeof(float));

        if (current == NULL) {
            free(input);
            free(output);

            for (size_t x=0; x<i; x++) {
                free(hidden_l[x]);
            }
            free(hidden_l);
            return (JARVIS_STATE){
                .reporter = Failure
            };
        }
        
        hidden_l[i] = current;
    }

    return (JARVIS_STATE){
        .reporter = Successful,

        .inputs = input,
        .hidden_layers = hidden_l,
        .outputs = output,

        .input_count = inputs,
        .hidden_layers_count = hidden,
        .neurons_per_hidden = per_hidden,
        .output_count = outs,

        .permission = not_doing,
        .activity = not_active,
        .memory = (JARVIS_MEMORY){0}, // fill out later...
        .values = (JARVIS_RETURN_VALUES){0} // fill out later...
    };
}

// frees memory then zeroes everything within the jarvis state
JARVIS_RETURN_STATUS kill_jarvis(JARVIS_STATE* state){
    if (state == NULL) return Failure;

    // free hidden layers
    for (size_t i=0; i<state->hidden_layers_count; i++){
        free(state->hidden_layers[i]);
    }
    free(state->hidden_layers);
    
    // free inputs and outputs
    free(state->inputs);
    free(state->outputs);

    state->inputs = NULL;
    state->hidden_layers = NULL;
    state->outputs = NULL;

    state->input_count = 0;
    state->hidden_layers_count = 0;
    state->neurons_per_hidden = 0;
    state->output_count = 0;

    state->activity = not_active;
    state->permission = not_doing;

    // todo free these once they become allocated
    state->memory = (JARVIS_MEMORY){0};
    state->values = (JARVIS_RETURN_VALUES){0};

    return Successful;
}

layer get_outputs(const JARVIS_STATE* state){
    if (state == NULL) {
        return NULL;
    }

    return state->outputs;
}