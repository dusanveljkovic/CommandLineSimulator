#include "../include/cmdinterpreter.h"
#include "../include/exceptions.h"
#include "../include/coloredOutput.h"
#include "../include/parser.h"
#include <queue>
#include <sstream>
#include <string>
#include <iostream>
#include <unordered_map>

using std::string;
using std::unordered_map;

CMDInterpreter* CMDInterpreter::interpreter_ = nullptr;

// Ucitava liniju sa standardnog ulaza i pre toga brise greske tj Crtl-D i flushuje ceo input stream
string CMDInterpreter::loadLine() {
  string line;

  clearerr(stdin);
  std::cin.clear();

  if (!getline(std::cin, line)) 
    throw SystemError("Can't _getline_");
  
  return line;
}

// Koristi parser da dobije red procitanih komanda koje obradjuje jednu po jednu.
// Prvo nalazi komandu u svojoj listi podrzanih zatim njenim argumentima dodaje izlaz prosle pokrenute komande
// Na kraju koristi polimorfnu metodu klase Command::run() za pokretanje komande i dobijanje izlaza
// Vraca izlaz na kraju pokretanja svih komandi
string CMDInterpreter::runLine(string& line) {
  string output;
  Parser* parser = Parser::getInstance();
  std::queue<ParsedCommand>* parsedCmds = parser->run(line);
  
  while(!parsedCmds->empty()) {
    ParsedCommand& currCommand = parsedCmds->front();
    parsedCmds->pop();
    Command& c = findCommand(currCommand.name);
    if(currCommand.args != nullptr && !output.empty()) 
      currCommand.args->putPreviousOutput(output);

    output = c.run(currCommand.args, currCommand.option);
  }

  delete parsedCmds;

  return output;
}

void CMDInterpreter::run() {
  std::cout << getPrompt() << " ";

  Parser* parser = Parser::getInstance();
  string currLine = loadLine();
  string output = runLine(currLine);

   *(parser->getOutputStream()) << output << std::endl;
}

Command& CMDInterpreter::findCommand(const string& cName) {
  unordered_map<string, Command&>::iterator it = supportedCommands.find(cName);
  if(it == supportedCommands.end()) 
    throw UnknownCommand(cName);
  
  return it->second;
} 

string CMDInterpreter::getSupportedCommands() {
  std::ostringstream output;
  output << GREEN << "[+] " << RESET << "Supported commands: ";
  unordered_map<string, Command&>::iterator it = supportedCommands.begin();

  while(it != supportedCommands.end()) {
    output << it->first  << " ";
    it++;
  }
  
  return output.str();
}
