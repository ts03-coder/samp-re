#pragma once
#include "Json.h"

Json ListTools();
Json CallTool(const std::string& name, const Json& arguments);   // result of tools/call; a tool error sets isError
void RunServer();                                                // never returns
