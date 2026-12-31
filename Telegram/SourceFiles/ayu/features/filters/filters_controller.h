// This is the source code of AyuGram for Desktop.
//
// We do not and cannot prevent the use of our code,
// but be respectful and credit the original author.
//
// Copyright @Radolyn, 2026
#pragma once

#include <QRegularExpression>

#include <memory>
#include <string>
#include <vector>

namespace FiltersController {

bool isEnabled(not_null<PeerData*> peer);
bool isBlocked(not_null<HistoryItem*> item);
bool isBlocked(not_null<PeerData*> peer);
bool filtered(not_null<HistoryItem*> historyItem);
void invalidate(not_null<HistoryItem*> item);

struct Pattern
{
	std::shared_ptr<QRegularExpression> pattern;
};

struct HashablePattern
{
	std::vector<char> id;
	Pattern pattern;

	bool operator==(const HashablePattern &other) const {
		return id == other.id;
	}
};

struct PatternHasher
{
	std::size_t operator()(const HashablePattern &p) const {
		std::string_view view(p.id.data(), p.id.size());
		return std::hash<std::string_view>{}(view);
	}
};

}
