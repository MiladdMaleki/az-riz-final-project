#include <gui/screenofshowbinaryfile_screen/screenOfShowBinaryFileView.hpp>
#include <gui/screenofshowbinaryfile_screen/screenOfShowBinaryFilePresenter.hpp>

screenOfShowBinaryFilePresenter::screenOfShowBinaryFilePresenter(screenOfShowBinaryFileView& v)
    : view(v)
{

}

void screenOfShowBinaryFilePresenter::activate()
{

}

void screenOfShowBinaryFilePresenter::deactivate()
{

}
void screenOfShowBinaryFilePresenter::goToDIRstate()
{
	view.changeToScreenDIR();
	model->goToDIRstate();
}
void screenOfShowBinaryFilePresenter::newtext(const char* str)
{
	view.newtext(str);
}
void screenOfShowBinaryFilePresenter::f_nextBytes()
{
	model->next_bufferBytes_BinaryFile();
}
void screenOfShowBinaryFilePresenter::f_backBytes()
{
	model->back_bufferBytes_BinaryFile();
}

