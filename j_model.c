#include "j_model.h"
#include <stdlib.h>

JARVIS_STATE init(size_t inputs, size_t hidden, size_t per_hidden, size_t outs){
    JARVIS_STATE model = {
        .reporter = Failure,

        .input_count = inputs,
        .hidden_layers_count = hidden,
        .neurons_per_hidden = per_hidden,
        .output_count = outs,

        .permission = manually_doing,
        .activity = not_active
    };

    return model;
}