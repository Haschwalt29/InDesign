#include "TemplateParser.h"
#include "DocumentManager.h"
#include "StyleManager.h"
#include "Logger.h"
#include <iostream>

using namespace InDesignAutoStyler;

int main() {
	Logger::getInstance().initialize("test.log", LogLevel::INFO);
	TemplateParser parser;
	StyleTemplate t = TemplateParser::createDefaultTemplate();
	DocumentManager dm;
	StyleManager sm(dm);
	dm.createNewDocument(612, 792);
	dm.importTextContent("Heading\nParagraph A\nParagraph B");
	StyleApplicationOptions opts{};
	opts.createMissingStyles = true;
	auto res = sm.applyTemplate(t, opts);
	if (res.errors > 0) {
		std::cerr << "Errors applying styles: " << res.errors << std::endl;
		return 1;
	}
	std::cout << "OK: styles applied: " << res.stylesApplied << std::endl;
	return 0;
}
