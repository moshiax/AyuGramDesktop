#pragma once

#include "boxes/abstract_box.h"

namespace Ui { class InputField; }

class EditRegexFilterBox final : public Ui::BoxContent {
public:
	EditRegexFilterBox(QWidget *parent);

protected:
	void prepare() override;
	void resizeEvent(QResizeEvent *event) override;
	void setInnerFocus() override;

private:
	void save();
	object_ptr<Ui::InputField> _text;
};
