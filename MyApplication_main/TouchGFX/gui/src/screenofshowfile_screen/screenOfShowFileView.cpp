#include <gui/screenofshowfile_screen/screenOfShowFileView.hpp>

screenOfShowFileView::screenOfShowFileView()
{

}

void screenOfShowFileView::setupScreen()
{
    screenOfShowFileViewBase::setupScreen();
}

void screenOfShowFileView::tearDownScreen()
{
    screenOfShowFileViewBase::tearDownScreen();
}
void screenOfShowFileView::goToDIRstate()
{
 presenter->goToDIRstate();
}
void screenOfShowFileView::setScrollSizeContainer(int numberOfLines)
{
	container1.setHeight(30*numberOfLines);
	container1.invalidate();
}


int screenOfShowFileView::gety()
{
    return scrollableContainer1.getScrolledY();
}
void screenOfShowFileView::newtext(const char* str)
{
    Unicode::strncpy(textArea1Buffer, str, sizeof(textArea1Buffer) / sizeof(textArea1Buffer[0]));

    textArea1.invalidate();

}

