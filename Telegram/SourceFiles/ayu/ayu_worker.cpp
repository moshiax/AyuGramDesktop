// This is the source code of AyuGram for Desktop.
//
// We do not and cannot prevent the use of our code,
// but be respectful and credit the original author.
//
// Copyright @Radolyn, 2024
#include "ayu_worker.h"

#include "apiwrap.h"
#include "ayu_settings.h"
#include "base/unixtime.h"
#include "core/application.h"
#include "data/data_user.h"
#include "data/entities.h"
#include "main/main_account.h"
#include "main/main_domain.h"
#include "main/main_session.h"

#include <mutex>

namespace AyuWorker {

std::unordered_map<ID, bool> state;
std::mutex stateMutex;

void markAsOnline(not_null<Main::Session*> session) {
	std::lock_guard lock(stateMutex);
	state[session->userId().bare] = true;
}

void lateInit() {
	std::lock_guard lock(stateMutex);
	for (const auto &[index, account] : Core::App().domain().accounts()) {
		if (const auto session = account->maybeSession()) {
			state.try_emplace(session->userId().bare, true);
		}
	}
}

void runOnce() {
	if (!Core::IsAppLaunched() || !Core::App().domain().started() || Core::Quitting()) {
		return;
	}

	const auto empty = [&] {
		std::lock_guard lock(stateMutex);
		return state.empty();
	}();
	if (empty) {
		lateInit();
	}

	const auto settings = &AyuSettings::getInstance();
	if (!settings->sendOfflinePacketAfterOnline) {
		return;
	}

	const auto t = base::unixtime::now();
	const auto invalidateAll = cOtherOnline() >= t;

	for (const auto &[index, account] : Core::App().domain().accounts()) {
		if (const auto session = account->maybeSession()) {
			const auto id = session->userId().bare;
			const auto isOnline = session->user()->lastseen().isOnline(t);
			const auto shouldUpdate = [&] {
				std::lock_guard lock(stateMutex);
				const auto i = state.try_emplace(id, true).first;
				const auto result = invalidateAll
					|| i->second
					|| isOnline;
				if (result) {
					i->second = false;
				}
				return result;
			}();
			if (shouldUpdate) {
				session->api().request(MTPaccount_UpdateStatus(
					MTP_bool(true)
				)).send();

				DEBUG_LOG(("[AyuGram] Sent offline for account with uid %1, invalidate %2").arg(id).arg(invalidateAll));
			}
		}
	}
}

void loop() {
	while (!Core::Quitting()) {
		runOnce();
		std::this_thread::sleep_for(std::chrono::seconds(3));
	}
}

void initialize() {
	std::thread t(loop);
	t.detach();
}

}
