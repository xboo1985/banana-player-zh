// Chinese for the bottom panel: the English the pages draw is looked up as it is drawn (Ui::text, Ui::textWidth),
// so no call site carries a second language and a string the table doesn't know is drawn as it is. On with
// BP_LANG=zh (or a Chinese LANG); off otherwise.
#pragma once
#include <string>

namespace i18n
{
	bool on();	// a Chinese language asked for
	const std::string& tr(const std::string& s);	// s, or its Chinese when the table has one
}
