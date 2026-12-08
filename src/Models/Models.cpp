#include <string>
#include <nlohmann/json_fwd.hpp>
#include <nlohmann/json.hpp>
#include "Adapter.h"
#include "ModelConfig.h"
#include <fstream>
#include <iostream>

// global namespaces
using json = nlohmann::json;




ModelConfigs selectedModelConfigs;

std::string modelApiKey;


ModelConfigs loadModelConfig(){
    std::ifstream configFile("./extra/.agents/active_model_config.json");
    json modelConfigs = json::parse(configFile);  
    return ModelConfigs{modelConfigs["model_provider"], modelConfigs["model_environment"],modelConfigs["model_name"],modelConfigs["model_api_endpoint"], modelConfigs["has_set_api_key"]  };
}

void getModelApiKey(){

    if(selectedModelConfigs.HAS_SET_API_KEY)
    {
        std::ifstream modelKeysFile("./extra/keys/model_keys.json");
        json modelApiKeyJson = json::parse(modelKeysFile);
        modelApiKey = modelApiKeyJson[selectedModelConfigs.MODEL_PROVIDER];
    }

}



void sendRequestToModel(std::string message, std::string systemPrompt, json tools) {
       

    setAdapterConfigs(selectedModelConfigs,systemPrompt,tools,modelApiKey);
    promptModel(message);
    // IMPLEMENT AND CALL THE PARSE FUNCTION IN THE ADAPTER FILE THEN RETURN THE PARSED RESPONSE HERE 
}


int initModel(){
    selectedModelConfigs =  loadModelConfig();
    getModelApiKey();
    return 0;
}