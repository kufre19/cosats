#pragma once

#ifndef json 

#include <nlohmann/json_fwd.hpp>
#include <nlohmann/json.hpp>
using json = nlohmann::json;
#endif // !json 

#ifndef string
#include <string>
#endif // !string

#ifndef ModelConfigs
#include "ModelConfig.h"
#endif // !ModelConfigs



void setAdapterConfigs(ModelConfigs provider, std::string systemPrompt, json tools, std::string modelApiKey);

void promptModel(std::string messageToModel);
