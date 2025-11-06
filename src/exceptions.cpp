#include "../include/exceptions.h"
#include "../include/coloredOutput.h"
#include <sstream>


Error::Error(int severity, const std::string& message) {
  std::ostringstream oss;
  oss << RED << "[";
  for(int i = 0; i < severity; i++)
    oss << "!";
  oss << "] " << RESET << message;

  this->message = oss.str();
  this->severity = severity;
}

std::string BadInput::formMessage(const std::string& message, const std::string& marker) {
  std::ostringstream oss;
  oss << "Error - unexpected characters: \n";
  oss << message << "\n";
  oss << marker << "\n";
  return oss.str();
}


