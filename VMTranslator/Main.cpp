#include "VMParser.h"
#include "CodeWriter.h"
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <vector>

namespace fs = std::filesystem;

static std::string baseName(const std::string& path) {
	size_t s = path.find_last_of("/\\");
	std::string f = (s == std::string::npos) ? path : path.substr(s + 1);
	return f.substr(0, f.find_last_of('.'));
}


static void translateFile(const std::string& path, CodeWriter& writer) {
	VMParser parser(path);
	writer.setFileName(baseName(path));          
	while (parser.hasMoreCommands()) {
		parser.advance();
		switch (parser.commandType()) {
		case CommandType::ARITHMETIC: writer.writeArithmetic(parser.arg1()); break;
		case CommandType::PUSH: writer.writePush(parser.arg1(), parser.arg2()); break;
		case CommandType::POP:  writer.writePop(parser.arg1(), parser.arg2()); break;
		case CommandType::LABEL:    writer.writeLabel(parser.arg1()); break;
		case CommandType::GOTO:     writer.writeGoto(parser.arg1()); break;
		case CommandType::IF:       writer.writeIf(parser.arg1()); break;
		case CommandType::FUNCTION: writer.writeFunction(parser.arg1(), parser.arg2()); break;
		case CommandType::CALL:     writer.writeCall(parser.arg1(), parser.arg2()); break;
		case CommandType::RETURN:   writer.writeReturn(); break;
		}
	}
}

int main(int argc, char* argv[]) {
	if (argc < 2) {
		std::cout << "Usage: VMTranslator file.vm | directory\n";
		return 1;
	}
	try {
		fs::path in = argv[1];
		if (in.filename().empty()) in = in.parent_path();      

		const bool isDir = fs::is_directory(in);
		std::vector<std::string> files;
		std::string outPath;

		if (isDir) {                                            
			for (const auto& e : fs::directory_iterator(in))
				if (e.path().extension() == ".vm") files.push_back(e.path().string());
			std::sort(files.begin(), files.end());
			outPath = (in / (in.filename().string() + ".asm")).string();   
		}
		else {                                                
			files.push_back(in.string());
			fs::path o = in;
			outPath = o.replace_extension(".asm").string();
		}

		std::ofstream out(outPath);
		if (!out) throw std::runtime_error("Couldn't open output file: " + outPath);
		CodeWriter writer(out);
		if (isDir) writer.writeInit();    

		for (const auto& f : files) translateFile(f, writer);
		std::cout << "Done -> " << outPath << "\n";
	}
	catch (const std::exception& e) {
		std::cerr << "Failure -> " << e.what() << "\n";
		return 1;
	}
}