#include "DocumentManager.h"
#include "Logger.h"
#include <iostream>

using namespace InDesignAutoStyler;

int main() {
	Logger::getInstance().initialize("test.log", LogLevel::INFO);
	DocumentManager dm;
	dm.createNewDocument(612, 792);
	if (!dm.importTextContent("Hello world\nThis is a test")) {
		std::cerr << "Import failed" << std::endl;
		return 1;
	}
	ExportOptions opts{};
	opts.outputFormat = "PDF";
	if (!dm.exportToPDF("out.pdf", opts)) {
		std::cerr << "Export failed" << std::endl;
		return 1;
	}
	std::cout << "OK: import and export simulated" << std::endl;
	return 0;
}
