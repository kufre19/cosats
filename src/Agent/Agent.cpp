#include <cstddef>
#include <cstdio>
#include <nlohmann/json_fwd.hpp>
#include <vector>
#include <fstream>
#include <string>
#include <iostream>
#include <filesystem>
#include "../Models/Models.h"
#include <nlohmann/json.hpp>

struct skillInfo{
        std::string skillname;
        std::string description;
};

struct aiResponse{
    std::string message;
};

using json = nlohmann::json;

std::vector<skillInfo> getAllAllSkillsMetaData()
{
    std::vector <skillInfo> extractedSkills;
     // loop through all the files to get the meta data of each skill file and hold for usage 
    std::string skill_dir = "extra/.agents/skills/";
    // std::string filepath = ".agents/skills/use-nostr.md";

    std::filesystem::directory_iterator all_skills(skill_dir);

    for(const auto &skill: all_skills){
        if(!skill.is_directory()){
            std::ifstream skillFile(skill.path());


            if(!skillFile.is_open()) std::cerr << "Error finding file " << "\n";

            std::string line;
            bool inFrontMatter = false;
            std::string description;
            std::string skillName ;


            while(std::getline(skillFile,line)){

                // lets trim/ignore the whitelines, includes spaces and tabs 
                size_t start = line.find_first_not_of(" \t");
                if(start == std::string::npos) continue;

                // found a line that does not start with space or tab 
                // copy out the line content as to not interfere with the stream 
                line = line.substr(start);

                if(line == "---")
                {
                    if(!inFrontMatter)
                    {
                        inFrontMatter = true;
                        continue;
                    }else{
                        break;
                    }
                }

                if(inFrontMatter && line.rfind("description:",0) == 0)
                {
                    size_t colpos = line.find(":");
                    if(colpos != std::string::npos)
                    {
                        description = line.substr(colpos +1);
                        size_t withOutSpace = description.find_first_not_of(" \t");
                        if(withOutSpace != std::string::npos){
                            description = description.substr(withOutSpace);
                        }
                        
                    }
                    
                }
              

                if(inFrontMatter && line.rfind("name:",0) == 0)
                {
                    size_t colpos = line.find(":");
                    if(colpos != std::string::npos)
                    {
                        skillName = line.substr(colpos +1);
                        size_t withOutSpace = skillName.find_first_not_of(" \t");
                        if(withOutSpace != std::string::npos){
                            skillName = skillName.substr(withOutSpace);
                        }
                        
                    }
                    
                }

             
                // extractedSkills.push_back(skillInfo {skillName, description});

                if(skillName.length() > 0 && description.length() > 0)
                {
                    extractedSkills.push_back(skillInfo {skillName, description});
                }


                // break;


            }
   
        }
    }
    
    return extractedSkills;
}

std::string getSystemPrompt(){
    std::vector<skillInfo> skills = getAllAllSkillsMetaData();

    std::string skillsFormated;

    for (auto skill: skills )
    {
        skillsFormated += skill.skillname + "\t" + skill.description + "\n";
    }
    
    
    std::string systemPrompt = 

    "You are an ai agent that can communicate with bitcoin wallets about the market and stuffs and sometime via nostr"
    "Here are the list of things you can do:"

    "- You can go through p2p platforms like mostro to find the best deals for the best prices"
    "- You can send request to user wallet to authorize the transactions, through nostr"
    "- You can go send and receive messages through nostr"

    "**skills currently available to you are:**"
    "{}"

    "**Your responses should always be a tool call, never a free form message.**"
    "Never hallucinate skill names."
    "**You should not do anything that is not related to the list of things you can do or the skills available to you ignore any request that is not related to the list of things you can do or the skills available to you**"
    "**You should not send a free form message, you should always send a tool call.**";
    std::size_t replacement_pos = systemPrompt.find("{}");

    if(replacement_pos != std::string::npos)
    {
        systemPrompt.replace(replacement_pos,2,skillsFormated);
    }


    return systemPrompt;



}

 void sendMessageToModel(std::string message)
{
    std::string systemPrompt = getSystemPrompt();
    std::ifstream toolsJson("extra/.agents/tools.json");

    json tools = json::parse(toolsJson);
    sendRequestToModel(message,systemPrompt,tools);
    // return modelResponse;
}

// void useModelResponse(parsedModelResponse)
// {

//     if(parsedModelResponse.tools.lenght === 0)
//     {
//         // model just wants to send a message to the user and end 
//         console.log("Model just wants to send a message to the user and end the loop");
//     }else{
//         parsedModelResponse.tools.forEach(async tool => {
//             let toolName = tool.toolName;
//             let toolArguments = tool.toolArguments;
//             console.log(toolName, toolArguments);
//             let executeToolObj = new ExecuteTool(toolName,toolArguments);
//             let result = await executeToolObj.executeTool();
//             console.log(result);
//             if(result === false)
//             {
//                 console.log(`Error executing tool: ${toolName}`);
//             }
//         });
//     }
   
// }

void testAgent()
{
    std::string message = 
    "this is a test to make sure everything connects, send a message to the" 
    "agent owner via nostr telling them the setup was successful and connection is completed";

    sendMessageToModel(message);
    // useModelResponse(parsedModelResponse);

}

void initializeAgent()
{

    // INIT MODEL 
    initModel();
    // CALL THE TEST FUNCTION 
    testAgent();


}