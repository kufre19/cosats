#include <stdio.h>
#include <string>
#include <nlohmann/json_fwd.hpp>
#include <nlohmann/json.hpp>
#include "Adapter.h"
#include "ModelConfig.h"
#include <filesystem>
#include <fstream>

// global namespaces
using json = nlohmann::json;




ModelConfigs selectedModelConfigs;

std::string modelApiKey;


ModelConfigs loadModelConfig(){
    std::ifstream configFile("active_model_config.json");
    json modelConfigs = json::parse(configFile);
    return ModelConfigs{modelConfigs["model_provider"], modelConfigs["model_enviroment"],modelConfigs["model_name"],modelConfigs["model_api_endpoint"], modelConfigs["has_set_api_key"]  };
}

void getModelApiKey(){

    if(selectedModelConfigs.HAS_SET_API_KEY)
    {
        std::ifstream modelApikeyFile("./keys/model_keys.json");
        json modelApiKeyJson = json::parse(modelApikeyFile);
        modelApiKey = modelApiKeyJson[selectedModelConfigs.MODEL_NAME];
    }

}



void sendRequestToModel(std::string message, std::string systemPrompt, json tools) {
       

    setAdapterConfigs(selectedModelConfigs,systemPrompt,tools,modelApiKey);
    let modelResponse = await modelAdapter.promptModel(message);
    return modelResponse;
}


int initModel(){
    selectedModelConfigs =  loadModelConfig();
    getModelApiKey();
    return 0;
}