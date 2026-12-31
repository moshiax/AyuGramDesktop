#include "ayu/features/filters/filters_utils.h"

#include "history/history_item.h"

namespace FilterUtils {

QString extractAllText(not_null<HistoryItem*> item, const Data::Group *group) {
	Q_UNUSED(group);
	return item->originalText().text;
}

} // namespace FilterUtils
