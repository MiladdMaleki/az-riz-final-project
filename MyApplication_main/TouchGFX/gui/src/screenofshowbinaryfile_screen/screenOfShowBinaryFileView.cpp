#include <gui/screenofshowbinaryfile_screen/screenOfShowBinaryFileView.hpp>

screenOfShowBinaryFileView::screenOfShowBinaryFileView()
{

}

void screenOfShowBinaryFileView::setupScreen()
{
    screenOfShowBinaryFileViewBase::setupScreen();
	container1.setHeight(30*10);
	container1.invalidate();
}

void screenOfShowBinaryFileView::tearDownScreen()
{
    screenOfShowBinaryFileViewBase::tearDownScreen();
}
void screenOfShowBinaryFileView::goToDIRstate()
{
 presenter->goToDIRstate();
}
void screenOfShowBinaryFileView::newtext(const char* str)
{
    Unicode::strncpy(textArea1Buffer, str, sizeof(textArea1Buffer) / sizeof(textArea1Buffer[0]));
    textArea1.invalidate();

}
void screenOfShowBinaryFileView::f_nextBytes()
{
	presenter->f_nextBytes();
}
void screenOfShowBinaryFileView::f_backBytes()
{
	presenter->f_backBytes();
}
