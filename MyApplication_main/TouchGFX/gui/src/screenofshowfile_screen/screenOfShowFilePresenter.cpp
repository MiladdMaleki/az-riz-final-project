#include <gui/screenofshowfile_screen/screenOfShowFileView.hpp>
#include <gui/screenofshowfile_screen/screenOfShowFilePresenter.hpp>

screenOfShowFilePresenter::screenOfShowFilePresenter(screenOfShowFileView& v)
    : view(v)
{

}

void screenOfShowFilePresenter::activate()
{

}

void screenOfShowFilePresenter::deactivate()
{

}

void screenOfShowFilePresenter::goToDIRstate()
{
	view.changeToScreenDIR();
	model->goToDIRstate();

}
void screenOfShowFilePresenter::setScrollSizeContainer(int numberOfLines)
{
	view.setScrollSizeContainer(numberOfLines);
}

int screenOfShowFilePresenter::gety()
{
 return view.gety();
}
void screenOfShowFilePresenter::newtext(const char* str)
{
	view.newtext(str);
}

