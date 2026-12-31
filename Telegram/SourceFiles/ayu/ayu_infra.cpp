// This is the source code of AyuGram for Desktop.
//
// We do not and cannot prevent the use of our code,
// but be respectful and credit the original author.
//
// Copyright @Radolyn, 2024
#include "ayu_infra.h"

#include "ayu_worker.h"
#include "ayu/ayu_fonts.h"
#include "ayu/ayu_settings.h"
#include "ayu/data/ayu_database.h"

namespace AyuInfra {

void initFonts() {
	auto settings = &AyuSettings::getInstance();

	AyuFonts::setMainFont(settings->mainFont);
	AyuFonts::setMonoFont(settings->monoFont);
}

void initDatabase() {
	AyuDatabase::initialize();
}

void initWorker() {
	AyuWorker::initialize();
}

void init() {
	initDatabase();
	initFonts();
	initWorker();
}

}
