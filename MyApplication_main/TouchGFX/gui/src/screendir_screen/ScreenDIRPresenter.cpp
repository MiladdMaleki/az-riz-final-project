#include <gui/screendir_screen/ScreenDIRView.hpp>
#include <gui/screendir_screen/ScreenDIRPresenter.hpp>

ScreenDIRPresenter::ScreenDIRPresenter(ScreenDIRView& v)
    : view(v)
{

}

void ScreenDIRPresenter::activate()
{

}

void ScreenDIRPresenter::deactivate()
{

}
void ScreenDIRPresenter::setPathDIRscreen(const char* path)
{
   view.setPathDIRscreen(path);
}
void ScreenDIRPresenter::set_lsdir_container_sreen(vector<DIR_file_struct> ls_dir)
{

  view.set_lsdir_container_sreen(ls_dir);
}

void ScreenDIRPresenter::goBackDIR()
{
    model->goBackDIR();
}

int ScreenDIRPresenter::getSelectedID()
{
    return  view.getSelectedID();
}

void ScreenDIRPresenter::gotoScreenShowFile()
{
  view.gotoScreenShowFile();//action gotoScreenShowFile called (change screen)
}
void ScreenDIRPresenter::gotoScreenShowBinaryFile()
{
  view.gotoScreenShowBinaryFile();//action gotoScreenShowBinaryFile called (change screen)
}
void ScreenDIRPresenter::setID(int x)
{
  view.setID(x);
}
