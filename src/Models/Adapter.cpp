#include "ModelConfig.h"
#include <nlohmann/json.hpp>
#include <nlohmann/json_fwd.hpp>
#include <string>

using json = nlohmann::json;

struct adapterConfig {
  ModelConfigs provider;
  std::string systemPrompt;
  json tools;
  std::string modelApiKey;
};

using adapterConfig = adapterConfig;

adapterConfig currentModelAdapConfig;

void setAdapterConfigs(ModelConfigs provider, std::string systemPrompt,
                       json tools, std::string modelApiKey) {

  currentModelAdapConfig =
      adapterConfig{provider, systemPrompt, tools, modelApiKey};
}

void promptModel(std::string messageToModel) {

  json systemPromptObj = json::parse("{}");
  json userMessage = json::parse("{}");

  if (currentModelAdapConfig.provider.MODEL_NAME == "openai") {

    json headers;

    headers["Content-Type"] = "application/json";
    headers["Authorization"] = "Bearer " + currentModelAdapConfig.modelApiKey;

    systemPromptObj["role"] = "system";
    systemPromptObj["content"] = currentModelAdapConfig.systemPrompt;

    systemPromptObj["role"] = "user";
    systemPromptObj["content"] = messageToModel;

    json body;
    body["model"] = currentModelAdapConfig.provider.MODEL_NAME;
    body["tools"] = currentModelAdapConfig.tools;
    body["tool_choice"] = "auto";
  }

  

  const response = await fetch(this.provider[configKey.MODEL_API_ENDPOINT], {
    method : 'POST',
    headers : this.headers,
    body : JSON.stringify(this.body)
  });

  const data = await response.json();
  // console.log(data.message.tool_calls[0].function.arguments);
  // console.log(data.message.tool_calls[0].function);
  // return;
  return await this.parseModelResponse(data);
}

// function to parse request / response from the model into data the agent
// object can use
async parseModelResponse(response) {
  let parsedResponse = {tools : []};
  let message = {};
  switch (this.provider[configKey.MODEL_PROVIDER]) {

  case "openai":
    console.log(response);
    message = response['choices'][0]['message'];
    parsedResponse.message = message;
    console.log(message);

    parsedResponse.content = message['content'];

    parsedResponse.message['tool_calls'].forEach(
        tool = > {let tool_arguments = JSON.parse(tool.function.arguments)
                                           parsedResponse.tools.push({
                                             toolName : tool.function.name,
                                             toolArguments : tool_arguments
                                           })

                 });

    break;
  case "qwen":
    console.log(response);
    message = response.message;
    parsedResponse.message = message;
    console.log(message);

    parsedResponse.content = message.content;

    parsedResponse.message.tool_calls.forEach(
        tool = > {let tool_arguments =
                      tool.function.arguments parsedResponse.tools.push({
                        toolName : tool.function.name,
                        toolArguments : tool_arguments
                      })

                 });
    break;
  default:
    break;
  }

  return parsedResponse;
}
