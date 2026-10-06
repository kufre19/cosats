#pragma once

#ifndef ModelConfigs

#ifndef string
#include <string>
#endif // !string

struct ModelConfigs{
    std::string MODEL_PROVIDER;
    std::string MODEL_ENVIROMENT;
    std::string MODEL_NAME;
    std::string MODEL_API_ENDPOINT;
    bool HAS_SET_API_KEY;

};

using ModelConfigs = ModelConfigs;
#endif // !ModelConfigs