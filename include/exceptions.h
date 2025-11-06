#ifndef _EXCEPTIONS_H
#define _EXCEPTIONS_H


#include <exception>
#include <string>

class Error : public std::exception {
private:
  int severity;
  std::string message;
  void formMessage();

protected:
  explicit Error(int severity, const std::string& message);

public:
  virtual const char* what() const noexcept override { return message.c_str(); }
};

class SemanticError : public Error {
public:
  explicit SemanticError(const std::string& message): Error(1, message) {}
};

class UnknownCommand : public Error {
public:
  explicit UnknownCommand(const std::string& cmdName): Error(1, "Unknown command: " + cmdName) {};
};

class SystemError : public Error {
public:
  explicit SystemError(const std::string& message): Error(3, message) {};
};

class BadInput : public Error {
private:
  static std::string formMessage(const std::string& line, const std::string& marker);
public:
  explicit BadInput(const std::string& line, const std::string& marker): Error(1, formMessage(line, marker)) {};
};

#endif // !__EXCEPTIONS_H
