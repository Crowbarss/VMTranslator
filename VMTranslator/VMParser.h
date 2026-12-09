#pragma once
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <stdexcept>


enum class CommandType { ARITHMETIC, PUSH, POP, LABEL, GOTO, IF, FUNCTION, CALL, RETURN };

class VMParser {
	std::vector<std::vector<std::string>> lines; 
	size_t pos = 0;
	std::vector<std::string> current;

public:
	explicit VMParser(const std::string& path) {
		std::ifstream in(path);
		if (!in.is_open())
			throw std::runtime_error("Unable to open file " + path);
		std::string line;
		while (std::getline(in, line)) {
			line = line.substr(0, line.find("//"));
			std::istringstream ss(line);
			std::vector<std::string> tokens;
			std::string t;
			while (ss >> t) tokens.push_back(t);
			if (!tokens.empty()) lines.push_back(tokens);
		}
	}

	bool hasMoreCommands() const { return pos < lines.size(); }
	void advance() { current = lines[pos++]; }

	CommandType commandType() const {
		const std::string& c = current[0];
		if (c == "push")     return CommandType::PUSH;
		if (c == "pop")      return CommandType::POP;
		if (c == "label")    return CommandType::LABEL;    
		if (c == "goto")     return CommandType::GOTO;      
		if (c == "if-goto")  return CommandType::IF;       
		if (c == "function") return CommandType::FUNCTION;  
		if (c == "call")     return CommandType::CALL;      
		if (c == "return")   return CommandType::RETURN;    
		static const char* arith[] = { "add","sub","neg","eq","gt","lt","and","or","not" };
		for (auto a : arith) if (c == a) return CommandType::ARITHMETIC;
		throw std::runtime_error("Unknown command: " + c);
	}

	std::string arg1() const {
		CommandType t = commandType();
		if (t == CommandType::ARITHMETIC) return current[0];
		if (t == CommandType::RETURN) return "";             
		if (current.size() < 2) throw std::runtime_error("Missing argument: " + current[0]);
		return current[1];
	}

	int arg2() const {
		if (current.size() < 3) throw std::runtime_error("Missing index: " + current[0]);
		return std::stoi(current[2]);
	}
};