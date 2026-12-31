#include "ayu/ui/boxes/edit_regex_filter.h"

#include "lang_auto.h"
#include "ayu/data/ayu_database.h"
#include "ayu/features/filters/filters_cache_controller.h"
#include "styles/style_boxes.h"
#include "styles/style_layers.h"
#include "styles/style_widgets.h"
#include "ui/widgets/fields/input_field.h"

#include <QtCore/QUuid>
#include <QRegularExpression>

EditRegexFilterBox::EditRegexFilterBox(QWidget *)
: _text(this, st::defaultInputField, tr::ayu_RegexFiltersPlaceholder(), QString()) {
}

void EditRegexFilterBox::prepare() {
	setTitle(tr::ayu_RegexFiltersAdd());
	setDimensions(st::boxWidth, st::contactPadding.top() + _text->height()
		+ st::contactPadding.bottom() + st::boxPadding.bottom());
	addButton(tr::lng_settings_save(), [=] { save(); });
	addButton(tr::lng_cancel(), [=] { closeBox(); });
	_text->submits() | rpl::start_with_next([=] { save(); }, _text->lifetime());
}

void EditRegexFilterBox::resizeEvent(QResizeEvent *event) {
	Ui::BoxContent::resizeEvent(event);
	_text->resize(width() - st::boxPadding.left() - st::boxPadding.right(), _text->height());
	_text->moveToLeft(st::boxPadding.left(), st::contactPadding.top());
}

void EditRegexFilterBox::setInnerFocus() {
	_text->setFocusFast();
}

void EditRegexFilterBox::save() {
	const auto expression = _text->getLastText().trimmed();
	if (expression.isEmpty()) {
		_text->showError();
		return;
	}
	const auto pattern = QRegularExpression(expression);
	if (!pattern.isValid()) {
		_text->showError();
		return;
	}
	const auto id = QUuid::createUuid().toString(QUuid::WithoutBraces).toUtf8();
	RegexFilter filter;
	filter.id.assign(id.begin(), id.end());
	filter.text = expression.toStdString();
	filter.enabled = true;
	filter.caseInsensitive = false;
	filter.dialogId.reset();
	AyuDatabase::addRegexFilter(filter);
	FiltersCacheController::rebuildCache();
	FiltersCacheController::fireUpdate();
	closeBox();
}
