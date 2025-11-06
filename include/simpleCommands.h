#ifndef _SIMPLE_COMMANDS_H
#define _SIMPLE_COMMANDS_H

#include "command.h"
#include <string>

class Echo : public Command {
private:
  std::string execute(Arguments* args, Option* opt) override;
public:
  std::string getName()                             override { return "echo"; } 
  int         getNArguments()                       override { return 1; }
};

class Prompt : public Command {
private:
  std::string execute(Arguments* args, Option* opt) override;
public:
  std::string getName()                             override { return "prompt"; } 
  int         getNArguments()                       override { return 1; }
};

class Time : public Command {
private:
  std::string execute(Arguments* args, Option* opt) override;
public:
  std::string getName()                             override { return "time"; } 
  int         getNArguments()                       override { return 0; }
};

class Date: public Command {
private:
  std::string execute(Arguments* args, Option* opt) override;
public:
  std::string getName()                             override { return "date"; } 
  int         getNArguments()                       override { return 0; }
};

class Touch : public Command {
private:
  std::string execute(Arguments* args, Option* opt) override;
public:
  std::string getName()                             override { return "touch"; } 
  int         getNArguments()                       override { return 1; }
};

class Truncate : public Command {
private:
  std::string execute(Arguments* args, Option* opt) override;
public:
  std::string getName()                             override { return "truncate"; } 
  int         getNArguments()                       override { return 1; }
};

class RM : public Command {
private:
  std::string execute(Arguments* args, Option* opt) override;
public:
  std::string getName()                             override { return "rm"; } 
  int         getNArguments()                       override { return 1; }
};

#endif
