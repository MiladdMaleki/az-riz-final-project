#ifndef SCREENOFSHOWFILEVIEW_HPP
#define SCREENOFSHOWFILEVIEW_HPP

#include <gui_generated/screenofshowfile_screen/screenOfShowFileViewBase.hpp>
#include <gui/screenofshowfile_screen/screenOfShowFilePresenter.hpp>

class screenOfShowFileView : public screenOfShowFileViewBase
{
public:
    screenOfShowFileView();
    virtual ~screenOfShowFileView() {}
    virtual void setupScreen();
    virtual void tearDownScreen();
    /*
     * my code
     */
    void goToDIRstate()override;
    void setScrollSizeContainer(int numberOfLines);
    int gety();
    void newtext(const char* str);

protected:
};

#endif // SCREENOFSHOWFILEVIEW_HPP
