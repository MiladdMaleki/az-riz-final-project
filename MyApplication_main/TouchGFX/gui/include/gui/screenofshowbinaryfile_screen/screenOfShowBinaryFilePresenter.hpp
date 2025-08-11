#ifndef SCREENOFSHOWBINARYFILEPRESENTER_HPP
#define SCREENOFSHOWBINARYFILEPRESENTER_HPP

#include <gui/model/ModelListener.hpp>
#include <mvp/Presenter.hpp>

using namespace touchgfx;

class screenOfShowBinaryFileView;

class screenOfShowBinaryFilePresenter : public touchgfx::Presenter, public ModelListener
{
public:
    screenOfShowBinaryFilePresenter(screenOfShowBinaryFileView& v);

    /**
     * The activate function is called automatically when this screen is "switched in"
     * (ie. made active). Initialization logic can be placed here.
     */
    virtual void activate();

    /**
     * The deactivate function is called automatically when this screen is "switched out"
     * (ie. made inactive). Teardown functionality can be placed here.
     */
    virtual void deactivate();

    virtual ~screenOfShowBinaryFilePresenter() {}

    void goToDIRstate();

    void newtext(const char* str)override;

    void f_nextBytes();

    void f_backBytes();


private:
    screenOfShowBinaryFilePresenter();

    screenOfShowBinaryFileView& view;
};

#endif // SCREENOFSHOWBINARYFILEPRESENTER_HPP
