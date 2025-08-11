#ifndef SCREENOFSHOWBINARYFILEVIEW_HPP
#define SCREENOFSHOWBINARYFILEVIEW_HPP

#include <gui_generated/screenofshowbinaryfile_screen/screenOfShowBinaryFileViewBase.hpp>
#include <gui/screenofshowbinaryfile_screen/screenOfShowBinaryFilePresenter.hpp>

class screenOfShowBinaryFileView : public screenOfShowBinaryFileViewBase
{
public:
    screenOfShowBinaryFileView();
    virtual ~screenOfShowBinaryFileView() {}
    virtual void setupScreen();
    virtual void tearDownScreen();

    virtual void goToDIRstate();

    virtual void newtext(const char* str);

    virtual void f_nextBytes();

    virtual void f_backBytes();

protected:
};

#endif // SCREENOFSHOWBINARYFILEVIEW_HPP
