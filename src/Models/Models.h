#pragma once

#ifndef json
#include <nlohmann/json_fwd.hpp> 
using json = nlohmann::json;
#endif

void sendRequestToModel(std::string message, std::string systemPrompt, json tools);
void initModel();

