#include "ModelConfig.h"
#include <nlohmann/json.hpp>
#include <nlohmann/json_fwd.hpp>
#include <string>
#include <cpr/cpr.h>
#include <iostream>

using json = nlohmann::json;

struct adapterConfig
{
  ModelConfigs provider;
  std::string systemPrompt;
  json tools;
  std::string modelApiKey;
};

using adapterConfig = adapterConfig;

adapterConfig currentModelAdapConfig;

void setAdapterConfigs(ModelConfigs provider, std::string systemPrompt, json tools, std::string modelApiKey)
{

  currentModelAdapConfig = adapterConfig{provider, systemPrompt, tools, modelApiKey};
}

// function to parse request / response from the model into data the agent
// object can use
void parseModelResponse(cpr::Response response)
{

  std::cout << response.text << std::endl;
  // let parsedResponse = {tools : []};
  // let message = {};

  // if (currentModelAdapConfig.provider.MODEL_NAME == "openai")
  // {
  //   console.log(response);
  //   message = response['choices'][0]['message'];
  //   parsedResponse.message = message;
  //   console.log(message);

  //   parsedResponse.content = message['content'];

  //   parsedResponse.message['tool_calls'].forEach(
  //       tool = > {let tool_arguments = JSON.parse(tool.function.arguments)
  //                                          parsedResponse.tools.push({
  //                                            toolName : tool.function.name,
  //                                            toolArguments : tool_arguments
  //                                          })

  //                });

  //   break;
  // }

  // return parsedResponse;
}

void promptModel(std::string messageToModel)
{

  json systemPromptObj = json::parse(R"({"role":"system"})");
  json userMessage = json::parse(R"({"role":"user"})");

  json body;
  json headers;

  if (currentModelAdapConfig.provider.MODEL_PROVIDER == "openai")
  {

    headers["Content-Type"] = "application/json";
    headers["Authorization"] = "Bearer " + currentModelAdapConfig.modelApiKey;

    systemPromptObj["role"] = "system";
    systemPromptObj["content"] = currentModelAdapConfig.systemPrompt;


    systemPromptObj["role"] = "user";
    systemPromptObj["content"] = messageToModel;

    body["model"] = currentModelAdapConfig.provider.MODEL_NAME;
    body["tools"] = currentModelAdapConfig.tools;
    body["tool_choice"] = "auto";

  }


  cpr::Response response = cpr::Post(cpr::Url{currentModelAdapConfig.provider.MODEL_API_ENDPOINT},
                                     cpr::Header{
                                      {"Authorization",headers.value("Authorization","")}, 
                                      {"Content-Type",headers["Content-Type"]}
                                    },
                                     cpr::Body{body.dump()}
                                    );

  parseModelResponse(response);
}
