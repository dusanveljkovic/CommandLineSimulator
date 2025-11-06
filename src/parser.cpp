#include "../include/parser.h"
#include "../include/exceptions.h"
#include <iostream>
#include <fstream>
#include <queue>

using std::string;
using std::vector;
using std::ostream;
using std::queue;
using std::pair;

Parser* Parser::parser_ = nullptr;

const static int maxSize = 512;

string& Parser::cutLineToSize(string& line) noexcept {
  if(line.size() > maxSize)
    line.erase(line.cbegin() + maxSize, line.cend());
  return line;
}

bool Parser::checkValid(const string& line, string& marker) noexcept {
  bool inQuotes = false;
  bool valid = true;
  marker.resize(line.size(), ' ');

  for(size_t i = 0; i < line.size(); i++) {
    char c = line[i];

    if(c == '\"') {
      if(i > 0 && line[i - 1] == '\\') continue;
      inQuotes = !inQuotes;
      continue;
    }

    if(!inQuotes) {
      if (!std::isalnum(c) && !std::isspace(c) && c != '|' && c != '>' && c != '.' && c != '<') {
        marker[i] = '^';
        valid = false;
      }
    }
  }
  return valid;
}

// Brise sve nepotrebne beline iz ulaza
string& Parser::cleanString(string& s) noexcept {
  std::string temp;
  temp.reserve(s.size());
  while(s.size() > 1) {
    char c = s.back();
    s.pop_back();

    if(!(std::isblank(c) && (std::isblank(s.back()) || s.back() == '>' || s.back() == '<' || s.back() == '|')))
      temp.push_back(c);
  }

  if(s.back() == ' ')
    s.pop_back();

  while(!temp.empty()) {
    if(! (temp.size() == 1 && std::isblank(temp.back())))
      s.push_back(temp.back());
    temp.pop_back();
  }
  return s;
}

// Deli komande po znaku '|'
vector<string>* Parser::splitCommands(const string& str) noexcept {
  vector<string>* tokens = new vector<string>;
  size_t startPosition = 0;
  size_t found;

  while((found = str.find('|', startPosition)) != string::npos) {
    string token = str.substr(startPosition, found - startPosition);

    if(!token.empty()) tokens->push_back(token);

    startPosition = found + 1;
  }

  string lastToken = str.substr(startPosition);
  if(!lastToken.empty()) tokens->push_back(lastToken);

  return tokens;
}

// Deli ulaz na stringove koji predstavljaju komande
// zatim jednu po jednu deli na reci i sve reci osim prve pretvara u argumente
// Na kraju kreira objekat strukture ParseCommand koji predstavlja procitanu komandu
// Vraca red ucitanih komanda
queue<ParsedCommand>* Parser::run(string& line) {
  queue<ParsedCommand>* allCmds = new queue<ParsedCommand>;

  line = cutLineToSize(line);
  string marker;
  if(!checkValid(line, marker)) throw BadInput(line, marker);
  line = cleanString(line);

  vector<string>* commandStrings = splitCommands(line);

  for(string& cmdString : *commandStrings) {
    vector<string>* parsedCmd = splitLine(cmdString);
    string name = parsedCmd->at(0);
    parsedCmd->erase(parsedCmd->begin());

    auto [arguments, option] = convertToArguments(*parsedCmd);
    ParsedCommand finalCmd = ParsedCommand(name, arguments, option);
    allCmds->push(finalCmd);

    delete parsedCmd;
  }

  delete commandStrings;

  return allCmds;
}

void Parser::print(queue<ParsedCommand>& q) {
  int i = 0;
  while(!q.empty()) {
    ParsedCommand ps = q.front();
    q.pop();
    std::cout << "[" << i << "] " "name [" << ps.name << "] args [";
    if (ps.args != nullptr) {
      ps.args->print();
    } 
    std::cout << "] ";
    if(ps.option != nullptr) std::cout << "option [" << ps.option->val << "]";
    std::cout << "\n";
    i++; 
  }
}

// Deli jednu komandu na niz reci odvojenih belinama
vector<string>* Parser::splitLine(const string& str) noexcept {
  vector<string>* words = new vector<string>();
  string word;
  bool quotes = false;

  for(size_t i = 0; i < str.size(); i++) {
    char currChar = str[i];

    if(currChar == '"') {
      if(quotes) {
        word.push_back(currChar);
        words->push_back(word);
        word.clear();
      } else {
        if(!word.empty()) {
          words->push_back(word);
          word.clear();
        }
        word.push_back(currChar);
      }
      quotes = !quotes;
    } else if (currChar == ' ' && !quotes) {
      if(!word.empty()) {
        words->push_back(word);
        word.clear();
      }
    } else {
      word.push_back(currChar);
    }
  }

  if(!word.empty()) {
    words->push_back(word);
  }
  return words;
}

// Niz reci nakon imena komande pretvara u niz argumenata odredjujuci im tip i jednu opciju
pair<Arguments*, Option*> Parser::convertToArguments(vector<string>& words) noexcept {
  vector<Argument>* tokens = new vector<Argument>();
  Option* option = nullptr;
  string token;
  size_t startPosition = 0, endPoisition;

  ArgumentType currArgType;

  for(string word : words) {
    char curr = word[0];
    startPosition = 1;
    endPoisition = word.size();
    if (word[endPoisition] == '\n') endPoisition -= 1;

    if(curr == '>') {
      if(word[1] == '>') {
        string token = word.substr(startPosition + 1, endPoisition - startPosition + 1);
        setOutputStream(token, true);
      } else {
        string token = word.substr(startPosition, endPoisition - startPosition);
        setOutputStream(token, false);
      }
      continue;
    }

    switch(curr) {
      case '-': 
        currArgType = ArgumentType::option;
        break;
      case '\"':
        endPoisition -= 1;
        currArgType = ArgumentType::string;
        break;
      case '<':
        currArgType = ArgumentType::filename;
        break;
      default:
        startPosition = 0;
        currArgType = ArgumentType::filename;
        break;
    }

    token = word.substr(startPosition, endPoisition - startPosition);

    if(currArgType == ArgumentType::option) {
      option = new Option(token);
    } else {
      tokens->push_back(Argument(currArgType, token));
    }
  }

  return {new Arguments(tokens), option};
}

void Parser::setOutputStream(string& filename, bool append) {
  std::ofstream* file = append ? new std::ofstream(filename, std::ios::app) : new std::ofstream(filename);
  if(file->fail()) 
    throw SystemError("Couldn't open file with name " + filename);
  
  outputStream = file;
}
