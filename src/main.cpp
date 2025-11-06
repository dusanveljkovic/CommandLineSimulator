#include <chrono>
#include <ctime>
#include <exception>
#include <iostream>
#include <string>
#include "../include/parser.h"
#include "../include/complexCommands.h"
#include "../include/cmdinterpreter.h"
#include "../include/simpleCommands.h"

using namespace std;

int main() {
  /*vector<string> tokens = tokenize("wc -w \"bufy tacka bu\"");*/
  /*for(int i = 0; i < tokens.size(); i++) {*/
  /*  cout << tokens[i] << endl;*/
  /*}*/

  CMDInterpreter* c = CMDInterpreter::getInstance();
  WC wcCmd = WC();
  Echo echoCmd = Echo();
  Time t = Time();
  Date d = Date();
  Touch touch = Touch();
  Prompt p = Prompt();
  Truncate tr = Truncate();
  RM rm = RM();
  Head head = Head();
  Batch batch = Batch();
  TR trr = TR();
  c->addSupportedCommand(p);
  c->addSupportedCommand(wcCmd);
  c->addSupportedCommand(echoCmd);
  c->addSupportedCommand(t);
  c->addSupportedCommand(d);
  c->addSupportedCommand(touch);
  c->addSupportedCommand(rm);
  c->addSupportedCommand(tr);
  c->addSupportedCommand(head);
  c->addSupportedCommand(batch);
  c->addSupportedCommand(trr);
  cout << c->getSupportedCommands() << endl;
  Parser* pr = Parser::getInstance();
  // string testS = "time | wc -c > time.txt";
  // pr->print(*pr->run(testS));
  while(true) {
    try {
      c->run();
    } catch (Error& e) {
      cout << e.what() << endl;
    }
  }

  return 0;
}
