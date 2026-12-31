#pragma once

#include <QString>
#include "base/basic_types.h"

class HistoryItem;
namespace Data { struct Group; }

namespace FilterUtils {
[[nodiscard]] QString extractAllText(not_null<HistoryItem*> item, const Data::Group *group);
}
