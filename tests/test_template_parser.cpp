#include "TemplateParser.h"
#include "Logger.h"
#include <iostream>

using namespace InDesignAutoStyler;

int main() {
	Logger::getInstance().initialize("test.log", LogLevel::INFO);
	TemplateParser parser;
	try {
		StyleTemplate t = parser.loadTemplate("templates/default_template.json");
		if (!t.isValid()) {
			std::cerr << "Template invalid" << std::endl;
			return 1;
		}
		std::cout << "OK: template loaded: " << t.name << std::endl;
		return 0;
	} catch (const std::exception& e) {
		std::cerr << "Exception: " << e.what() << std::endl;
		return 1;
	}
}
