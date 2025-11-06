#ifndef _CMDINTEPRETER_H
#define _CMDINTEPRETER_H

#include <string>
#include <tuple>
#include <unordered_map>
#include "command.h"

/*
  * Klasa koja predstavlja interfejs komandne linije, poseduje mapu koja mapira ime komande u konkretan objekat komande.
  * Funkcija run sluzi za pokretanje komandne linije, ispis prompra i unos jedne po jedne linije
  */

class CMDInterpreter {
private:
  static CMDInterpreter*                    interpreter_;
  std::unordered_map<std::string, Command&> supportedCommands;
  std::string                               promptSign = "$";

  std::string loadLine();
  Command&    findCommand(const std::string& cName);
public:
  static CMDInterpreter*  getInstance();
  std::string             runLine(std::string& line);
  std::string             getSupportedCommands();
  void                    run();

  void        addSupportedCommand(Command& cmd)       { supportedCommands.emplace(cmd.getName(), cmd); }
  std::string getPrompt()                             { return promptSign; };
  void        setPrompt(const std::string newPrompt)  { promptSign = newPrompt; };
};

inline CMDInterpreter* CMDInterpreter::getInstance() {
  if(interpreter_ == nullptr)
    interpreter_ = new CMDInterpreter();
  return interpreter_;
}

#endif // !_CMDINTEPRETER_H

