#include "../include/simpleCommands.h"
#include "../include/cmdinterpreter.h"
#include <ctime>
#include <fstream>
#include <iomanip>
#include <sstream>

using std::string;
using std::to_string;
using std::stringstream;
using std::setw;

string Echo::execute(Arguments* args, Option* opt) {
  return args->getAnyArgument();
}

string Prompt::execute(Arguments* args, Option* opt) {
  string p = args->getStringArgument();
  CMDInterpreter::getInstance()->setPrompt(p);
  return CMDInterpreter::getInstance()->getPrompt();
}

string Time::execute(Arguments* args, Option* opt) {
  std::time_t t = std::time(0);
  std::tm* now = std::localtime(&t);
  stringstream ss;

  ss << setw(2) << to_string(now->tm_hour) << ":" 
    << setw(2) << to_string(now->tm_min) <<":" 
    << setw(2) << to_string(now->tm_sec);

  return ss.str();
}

string Date::execute(Arguments* args, Option* opt) {
  std::time_t t = std::time(0);
  std::tm* now = std::localtime(&t);
  stringstream ss;

  ss << to_string(now->tm_year + 1900) << "-" 
    << setw(2) << to_string(now->tm_mon) << "-"
    << setw(2) << to_string(now->tm_mday);

  return ss.str();
}

string Touch::execute(Arguments* args, Option* opt) {
  string filename = args->getFilenameArgument();
  std::ifstream file(filename); 

  if(file.good()) {
    file.close();
    return "File with the name " + filename + " already exists!";
  }

  std::ofstream f(filename);
  if(!f.is_open())
    throw SystemError("Can't create file " + filename);

  f.close();

  return "";
}

string Truncate::execute(Arguments* args, Option* opt) {
  string filename = args->getFilenameArgument();

  if (std::remove(filename.c_str()) != 0)
    throw SystemError("Can't delete file " + filename);

  std::ofstream f(filename);
  if(!f.is_open())
    throw SystemError("Can't create file " + filename);
  f.close();

  return "";
}
 
string RM::execute(Arguments* args, Option* opt) {
  string filename = args->getFilenameArgument();

  if (std::remove(filename.c_str()) != 0)
    throw SystemError("Can't delete file " + filename);

  return "";
}
