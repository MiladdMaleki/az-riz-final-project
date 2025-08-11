#ifndef SCREENDIRPRESENTER_HPP
#define SCREENDIRPRESENTER_HPP

#include <gui/model/ModelListener.hpp>
#include <mvp/Presenter.hpp>

using namespace touchgfx;

class ScreenDIRView;

class ScreenDIRPresenter : public touchgfx::Presenter, public ModelListener
{
public:
    ScreenDIRPresenter(ScreenDIRView& v);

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
    virtual ~ScreenDIRPresenter() {}

    /*
     * my code
     */
    void setPathDIRscreen(const char* path)override;
    void set_lsdir_container_sreen(vector<DIR_file_struct> ls_dir)override;
    void goBackDIR();
    int getSelectedID()override;
    void gotoScreenShowFile()override;
    void gotoScreenShowBinaryFile()override;
    void setID(int x)override;

private:
    ScreenDIRPresenter();

    ScreenDIRView& view;
};

#endif // SCREENDIRPRESENTER_HPP
