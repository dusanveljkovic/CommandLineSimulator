#include "../include/complexCommands.h"
#include "../include/exceptions.h"
#include "../include/cmdinterpreter.h"
#include <cstddef>
#include <sstream>
#include <string>

using std::string;

string WC::execute(Arguments* args, Option* opt) {
  if (opt == nullptr || opt->val.empty())
    throw SemanticError("Command " + getName() + " not supplied with required option");

  const string option = opt->val;
  const string& text = args->getAnyArgument();

  if(option == "w")
    return countWords(text);
  else if(option == "c")
    return countCharacters(text);
  else
    throw SemanticError("Command " + getName() + " doesn't support option -" + option);
}

string WC::countWords(const std::string& text) {
  if(text.empty()) return "0";

  bool inSpace = false;
  int words = 1;

  for(size_t i = 0; i < text.size(); i++) {
    if(isspace(text[i]))
      inSpace = true;
    else if (inSpace) {
      words++;
      inSpace = false;
    }
  }

  return std::to_string(words);
}

string WC::countCharacters(const std::string& text) {
  return std::to_string(text.size());
}

string TR::execute(Arguments* args, Option* opt) {
  const string text = args->size() == 1 ? args->getIO() : args->getAnyArgument();
  const string what = args->getStringArgument();
  const string with = args->maybeGetStringArgument();

  std::ostringstream oss;
  size_t pos = 0, lastPos = 0;

  while((pos = text.find(what, lastPos)) != string::npos) {
    oss.write(text.data() + lastPos, pos - lastPos);
    oss << with;
    lastPos = pos + what.length();
  }

  oss.write(text.data() + lastPos, text.length() - lastPos);

  return oss.str();
}

string Head::execute(Arguments* args, Option* opt) {
  if (opt == nullptr || opt->val.empty())
    throw SemanticError("Command " + getName() + " not supplied with required option");

  const string option = opt->val;
  const string text = args->getAnyArgument();

  if(option[0] != 'n') 
    throw SemanticError("Command " + getName() + " doesn't support option -" + option);

  const string count = option.substr(1);
  if(count.size() > 5 || count.size() == 0) 
    throw SemanticError("Count must be between 0 and 99999");

  return getNLines(text, std::atoi(count.c_str()));
}

string Head::getNLines(const string& text, int count) {
  std::ostringstream oss;
  std::istringstream iss(text);
  string line;

  while(count-- > 0 && std::getline(iss, line)) 
    oss << line << (count > 0 ? "\n" : ""); 
  

  return oss.str();
}

string Batch::execute(Arguments* args, Option* opt) {
  const string text = args->getAnyArgument();
  CMDInterpreter* cmdi = CMDInterpreter::getInstance();
  std::istringstream iss(text);
  string line, output;

  while(std::getline(iss, line)) 
    output = cmdi->runLine(line);
  
  return output;
}
