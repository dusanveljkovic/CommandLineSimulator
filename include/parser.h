#ifndef _PARSER_H
#define _PARSER_H

#include <ostream>
#include <string>
#include <vector>
#include <iostream>
#include <queue>
#include "argumentTypes.h"


typedef struct ParsedCommand {
  std::string name;
  Arguments*  args;
  Option*     option;

  ParsedCommand(std::string n, Arguments* as, Option* o): name(n), option(o), args(as) {};
} ParsedCommand;

class Parser {
private:
  static Parser* parser_;
  std::ostream* outputStream = &std::cout;

  std::string& cutLineToSize(std::string& line) noexcept;
  std::string& cleanString(std::string& str) noexcept;

  // void setIOFiles(std::vector<std::string>* words);
  std::ostream* openOutputFile(std::string filename, bool append);
  void setOutputStream(std::string& filename, bool append);
  std::vector<std::string>*       splitLine(const std::string& str) noexcept;
  std::vector<std::string>*       splitCommands(const std::string& str) noexcept;
  std::pair<Arguments*, Option*>  convertToArguments(std::vector<std::string>& words) noexcept; 
  bool                            checkValid(const std::string& str, std::string& marker) noexcept;
public:
  static Parser* getInstance();

  std::queue<ParsedCommand>*  run(std::string& line);
  void                        print(std::queue<ParsedCommand>& ps);

  std::ostream* getOutputStream();
};

inline Parser* Parser::getInstance() {
  if(parser_ == nullptr)
    parser_ = new Parser();
  return parser_;
}

inline std::ostream* Parser::getOutputStream() {
  return outputStream;
}

#endif // _PARSER_H
