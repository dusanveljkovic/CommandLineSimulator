#ifndef _ARGUMENT_TYPES_H
#define _ARGUMENT_TYPES_H
#include <string>
#include <vector>

enum class ArgumentType {any, option, io, string, filename, file};
typedef struct Argument {
  ArgumentType  type;
  std::string   val;

  Argument(ArgumentType t, std::string v): type(t), val(v) {};
}Argument;

typedef struct Option {
  ArgumentType  type = ArgumentType::option;
  std::string   val;

  Option(std::string v): val(v) {};
} Option;

class Arguments {
private:
  std::vector<Argument>*                args;
  std::vector<Argument>::const_iterator it;

  static std::string  readFromSTDIO(); 
  static std::string  readFile(const std::string& filename);
  std::string         getArgument(ArgumentType wantedArgType, bool readFromFile = false);
public:
  void print();
  void putPreviousOutput(const std::string& output);
  
  Arguments(std::vector<Argument>* ar): args(ar), it(args->cbegin()) {}
  ~Arguments();

  inline int size()                           { return args->size(); }
  inline std::string getIO()                  { return readFromSTDIO(); }
  inline std::string getAnyArgument()         { return getArgument(ArgumentType::any, true); }
  inline std::string getFilenameArgument()    { return getArgument(ArgumentType::filename, false); }
  inline std::string getStringArgument()      { return getArgument(ArgumentType::string, false); }
  inline std::string maybeGetStringArgument() { return it == args->cend() ? "" : getStringArgument(); }
};

#endif
