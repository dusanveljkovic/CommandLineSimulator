#ifndef _COMMAND_H
#define _COMMAND_H

#include "argumentTypes.h"
#include "exceptions.h"
#include <string>
#include <vector>

/*
  * Klasa iz koje su izvedene sve komande.
  * Potrebno je redefinisati funkcije za dohvatanje imena, broja argumenta i execute funkciju koja
  * obradjuje argumente i opcije i vraca izlaz pokretanja komande
  */
class Command {
protected:
  virtual std::string execute(Arguments* args, Option* opt) = 0;

public:
  virtual std::string getName() = 0;
  virtual int         getNArguments() { return 0;}

  virtual std::string run(Arguments* args, Option* opt) {
    checkNumberOfArguments(args);
    return execute(args, opt);
  }

  void checkNumberOfArguments(Arguments* args) {
    if(args->size() > getNArguments())
      throw SemanticError("Command " + getName() + " takes at most " 
                          + std::to_string(getNArguments()) + " arguments but was supplied " 
                          + std::to_string(args->size()));
  }
 
};

#endif // !_COMMAND_H
