#ifndef SCREENDIRVIEW_HPP
#define SCREENDIRVIEW_HPP

#include <gui_generated/screendir_screen/ScreenDIRViewBase.hpp>
#include <gui/screendir_screen/ScreenDIRPresenter.hpp>

class ScreenDIRView : public ScreenDIRViewBase
{
public:
    ScreenDIRView();
    virtual ~ScreenDIRView() {}
    virtual void setupScreen();
    virtual void tearDownScreen();

     /*
      * my code
      */
    void setPathDIRscreen(const char* path);
    void set_lsdir_container_sreen(vector<DIR_file_struct> ls_dir);
    void setID(int x);
    void deleteItems();
    int  getSelectedID();
    void goBackDIR()override;//screen base
protected:
};

#endif // SCREENDIRVIEW_HPP
