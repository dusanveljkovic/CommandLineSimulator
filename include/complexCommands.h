#ifndef _COMPLEX_CMD_H
#define _COMPLEX_CMD_H

#include "command.h"
#include <string>
#include <unordered_map>

class WC : public Command {
private:
  std::string         execute(Arguments* args, Option* opt) override;
  static std::string  countWords(const std::string&);
  static std::string  countCharacters(const std::string&);

public:
  std::string getName()                             override { return "wc"; }
  int         getNArguments()                       override { return 1; }
};

class TR : public Command {
private:
  std::string execute(Arguments* args, Option* opt) override;

public:
  std::string getName()                             override { return "tr"; }
  int         getNArguments()                       override { return 3; }
};

class Head : public Command {
private:
  std::string         execute(Arguments* args, Option* opt) override;
  static std::string  getNLines(const std::string& text, int count);

public:
  std::string getName()                             override { return "head"; }
  int         getNArguments()                       override { return 1; }
};

class Batch : public Command {
private:
  std::string execute(Arguments* args, Option* opt) override;

public:
  std::string getName()                             override { return "batch"; }
  int         getNArguments()                       override { return 1; }
};
#endif
