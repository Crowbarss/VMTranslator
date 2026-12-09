#pragma once
#include <string>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <unordered_map>

class CodeWriter {
public:
	explicit CodeWriter(std::ostream& out) : out_(out) {}
	void setFileName(const std::string& name) { fileName_ = name; currentFunction_.clear(); }
	void writeInit() {
		emit("@256 D=A @SP M=D");
		writeCall("Sys.init", 0);
	}
	void writeArithmetic(const std::string& cmd) {
		auto it = BINARY.find(cmd);
		if (it != BINARY.end()) {
			emit("@SP AM=M-1 D=M A=A-1 " + it->second);
			return;
		}
		if (cmd == "neg") emit("@SP A=M-1 M=-M");
		else if (cmd == "not") emit("@SP A=M-1 M=!M");
		else if (cmd == "eq") writeEquality();
		else if (cmd == "gt" || cmd == "lt") writeComparison(cmd);
		else throw std::runtime_error("Unknown arithmetic command: " + cmd);
	}
	void writePush(const std::string& seg, int i) {
		std::string fixed = fixedAddr(seg, i);
		std::string idx = std::to_string(i);
		std::string load = seg == "constant" ? "@" + idx + " D=A" : !fixed.empty() ? "@" + fixed + " D=M" : "@" + base(seg) + " D=M @" + idx + " A=D+A D=M";
		emit(load + " " + PUSH_D);
	}
	void writePop(const std::string& seg, int i) {
		std::string fixed = fixedAddr(seg, i);
		if (!fixed.empty()) {
			emit("@SP AM=M-1 D=M @" + fixed + " M=D");
		}
		else {
			emit("@" + base(seg) + " D=M @" + std::to_string(i) + " D=D+A @R13 M=D " + "@SP AM=M-1 D=M @R13 A=M M=D");
		}
	}
	void writeLabel(const std::string& label) { emit("(" + scoped(label) + ")"); }
	void writeGoto(const std::string& label) { emit("@" + scoped(label) + " 0;JMP"); }
	void writeIf(const std::string& label) { emit("@SP AM=M-1 D=M @" + scoped(label) + " D;JNE"); }
	void writeFunction(const std::string& f, int nVars) {
		currentFunction_ = f;
		std::string s = "(" + f + ")";
		for (int k = 0; k < nVars; ++k) s += " @SP A=M M=0 @SP M=M+1";
		emit(s);
	}
	void emit(const std::string& s) {
		std::istringstream ss(s);
		std::string ins;
		while (ss >> ins) out_ << ins << "\n";
	}
	std::string scoped(const std::string& label) const {
		return currentFunction_.empty() ? label : currentFunction_ + "$" + label;
	}
	std::string fixedAddr(const std::string& seg, int i) const {
		if (seg == "temp") return "R" + std::to_string(5 + i);
		if (seg == "static") return fileName_ + "." + std::to_string(i);
		if (seg == "pointer") return i == 0 ? "THIS" : "THAT";
		return "";
	}
	static const std::string& base(const std::string& seg) {
		auto it = BASE.find(seg);
		if (it == BASE.end()) throw std::runtime_error("Unknown segment: " + seg);
		return it->second;
	}
	static void replaceAll(std::string& s, const std::string& from, const std::string& to) {
		if (from.empty()) return;
		for (size_t p = 0; (p = s.find(from, p)) != std::string::npos; p += to.size()) {
			s.replace(p, from.size(), to);
		}
	}
private:
	inline static const std::unordered_map<std::string, std::string> BASE = {
		{ "local", "LCL" },{ "argument", "ARG" },{ "this", "THIS" },{ "that", "THAT" } };
	inline static const std::unordered_map<std::string, std::string> BINARY = {
		{ "add", "M=M+D" },{ "sub", "M=M-D" },{ "and", "M=M&D" },{ "or", "M=M|D" } };
	inline static const std::string PUSH_D = "@SP A=M M=D @SP M=M+1";
	inline static const std::string SUB = "@SP A=M D=M @SP A=M-1 D=M-D";

	std::ostream& out_;
	std::string fileName_ = "Main";
	std::string currentFunction_;
	int labelCount_ = 0, retCount_ = 0;

public:
	void writeCall(const std::string& f, int nArgs) {
		std::string ret = (currentFunction_.empty() ? "BOOT" : currentFunction_)
			+ "$ret." + std::to_string(retCount_++);
		std::string s = "@" + ret + " D=A " + PUSH_D;
		for (const char* r : { "LCL", "ARG", "THIS", "THAT" })
			s += std::string(" @") + r + " D=M " + PUSH_D;
		s += " @SP D=M @" + std::to_string(nArgs + 5) + " D=D-A @ARG M=D"
			" @SP D=M @LCL M=D"
			" @" + f + " 0;JMP (" + ret + ")";
		emit(s);
	}
	void writeReturn() {
		std::string s = "@LCL D=M @R14 M=D @5 A=D-A D=M @R15 M=D @SP AM=M-1 D=M @ARG A=M M=D @ARG D=M+1 @SP M=D";
		for (const char* r : { "THAT", "THIS", "ARG", "LCL" })
			s += std::string(" @R14 AM=M-1 D=M @") + r + " M=D";
		s += " @R15 A=M 0;JMP";
		emit(s);
	}
private:
	void writeEquality() {
		std::string n = std::to_string(labelCount_++);
		emit("@SP AM=M-1 D=M A=A-1 D=M-D M=-1 @EQ_END_" + n + " D;JEQ @SP A=M-1 M=0 (EQ_END_" + n + ")");
	}
	void writeComparison(const std::string& cmd) {
		bool gt = (cmd == "gt");
		std::string t = R"(
            @SP AM=M-1 D=M
            @{P}_YNEG_{N} D;JLT
            @SP A=M-1 D=M
            @{P}_{XT}_{N} D;JLT
            {SUB} @{P}_TRUE_{N} D;{SAME}
            @{P}_FALSE_{N} 0;JMP
            ({P}_YNEG_{N})
            @SP A=M-1 D=M
            @{P}_{YT}_{N} D;JGE
            {SUB} @{P}_TRUE_{N} D;{SAME}
            ({P}_FALSE_{N}) @SP A=M-1 M=0 @{P}_END_{N} 0;JMP
            ({P}_TRUE_{N})  @SP A=M-1 M=-1
            ({P}_END_{N})
        )";
		replaceAll(t, "{P}", gt ? "GT" : "LT");
		replaceAll(t, "{N}", std::to_string(labelCount_++));
		replaceAll(t, "{XT}", gt ? "FALSE" : "TRUE");
		replaceAll(t, "{YT}", gt ? "TRUE" : "FALSE");
		replaceAll(t, "{SAME}", gt ? "JGT" : "JLT");
		replaceAll(t, "{SUB}", SUB);
		emit(t);
	}
};