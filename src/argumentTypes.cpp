#include "../include/argumentTypes.h"
#include "../include/exceptions.h"
#include <fstream>
#include <iostream>
#include <sstream>

using std::string;

string Arguments::readFile(const string& filename) {
  std::ifstream file(filename);
  if(file.fail()) 
    throw SystemError("Couldn't open file with name " + filename);
  
  std::stringstream ss;
  ss << file.rdbuf();
  file.close();
  return ss.str();
}

string Arguments::readFromSTDIO() {
  std::ostringstream oss;
  string line;

  while(std::getline(std::cin, line)) 
    oss << line << "\n";
  
  return oss.str();
}

void Arguments::print() {
  for(Argument ar : *args) 
    std::cout << ar.val << ", ";
  
}

void Arguments::putPreviousOutput(const string& output) {
  args->insert(args->begin(), Argument(ArgumentType::string, output));
  it = args->cbegin();
}

string Arguments::getArgument(ArgumentType wantedArgType, bool readFromFile) {
  if(it == args->cend()) {
    if(wantedArgType == ArgumentType::any || wantedArgType == ArgumentType::io)
      return readFromSTDIO();
  }

  Argument currentArgument = *it;
  it++;

  if(wantedArgType != ArgumentType::any) {
    if(currentArgument.type != wantedArgType)
      throw SemanticError("Command does not support argument of type at supplied position");
  }


  if(currentArgument.type == ArgumentType::filename && readFromFile)
    return readFile(currentArgument.val);
  return currentArgument.val;
}
